package main

import (
	"context"
	"fmt"
	"time"

	authv1 "k8s.io/api/authentication/v1"
	corev1 "k8s.io/api/core/v1"
	rbacv1 "k8s.io/api/rbac/v1"
	metav1 "k8s.io/apimachinery/pkg/apis/meta/v1"
	"k8s.io/apimachinery/pkg/types"
	"k8s.io/client-go/dynamic"
	"k8s.io/client-go/kubernetes"
	"k8s.io/client-go/rest"
)

const helmIdentityName = "platform-helm-deployer"

// NewHelmIdentityFactory must receive trusted in-cluster configuration, not user input.
// First provisioning only: existing identities are never adopted or overwritten.
func NewHelmIdentityFactory(config *rest.Config) (func(context.Context, string, types.UID) (dynamic.Interface, error), error) {
	if config == nil {
		return nil, fmt.Errorf("missing Kubernetes config")
	}
	admin, err := kubernetes.NewForConfig(config)
	if err != nil {
		return nil, err
	}
	return func(ctx context.Context, namespace string, uid types.UID) (dynamic.Interface, error) {
		verify := func() error {
			ns, e := admin.CoreV1().Namespaces().Get(ctx, namespace, metav1.GetOptions{})
			if e != nil {
				return e
			}
			if uid == "" || ns.UID != uid || ns.DeletionTimestamp != nil || ns.Labels["platform-client"] != "true" || ns.Labels["pod-security.kubernetes.io/enforce"] != "restricted" {
				return fmt.Errorf("invalid client namespace identity")
			}
			return nil
		}
		if err := verify(); err != nil {
			return nil, err
		}
		disabled := false
		sa, err := admin.CoreV1().ServiceAccounts(namespace).Create(ctx, &corev1.ServiceAccount{ObjectMeta: metav1.ObjectMeta{Name: helmIdentityName, Namespace: namespace}, AutomountServiceAccountToken: &disabled}, metav1.CreateOptions{FieldManager: "admin-api-helm-identity"})
		if err != nil {
			return nil, fmt.Errorf("create deployment service account: %w", err)
		}
		if err := verify(); err != nil {
			return nil, err
		}
		_, err = admin.RbacV1().RoleBindings(namespace).Create(ctx, &rbacv1.RoleBinding{ObjectMeta: metav1.ObjectMeta{Name: helmIdentityName, Namespace: namespace}, RoleRef: rbacv1.RoleRef{APIGroup: rbacv1.GroupName, Kind: "ClusterRole", Name: helmIdentityName}, Subjects: []rbacv1.Subject{{Kind: "ServiceAccount", Name: helmIdentityName, Namespace: namespace}}}, metav1.CreateOptions{FieldManager: "admin-api-helm-identity"})
		if err != nil {
			return nil, fmt.Errorf("create deployment role binding: %w", err)
		}
		if err := verify(); err != nil {
			return nil, err
		}
		current, err := admin.CoreV1().ServiceAccounts(namespace).Get(ctx, helmIdentityName, metav1.GetOptions{})
		if err != nil {
			return nil, err
		}
		if current.UID != sa.UID || current.DeletionTimestamp != nil {
			return nil, fmt.Errorf("deployment identity changed")
		}
		seconds := int64(600)
		token, err := admin.CoreV1().ServiceAccounts(namespace).CreateToken(ctx, helmIdentityName, &authv1.TokenRequest{Spec: authv1.TokenRequestSpec{ExpirationSeconds: &seconds}}, metav1.CreateOptions{})
		if err != nil {
			return nil, fmt.Errorf("request deployment token: %w", err)
		}
		if token.Status.Token == "" || !token.Status.ExpirationTimestamp.Time.After(time.Now()) || token.Status.ExpirationTimestamp.Time.After(time.Now().Add(11*time.Minute)) {
			return nil, fmt.Errorf("unexpected deployment token lifetime")
		}
		// Strip admin credentials and custom transport; preserve trusted endpoint and TLS CA.
		restricted := rest.AnonymousClientConfig(config)
		restricted.BearerToken = token.Status.Token
		restricted.Timeout = 30 * time.Second
		if err := verify(); err != nil {
			return nil, err
		}
		return dynamic.NewForConfig(restricted)
	}, nil
}
