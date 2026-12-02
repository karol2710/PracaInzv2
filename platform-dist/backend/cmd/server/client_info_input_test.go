package main

import (
	"encoding/json"
	"strings"
	"testing"
)

func TestClientInfoInput(t *testing.T) {
	good := `{"clientName":" Firma Ż ","businessNumber":"00123","phoneNumber1":"+48 123","physicalAddress":{"city":"Wrocław"},"mailingAddress":{"mailingName":"Firma"},"revision":"r1"}`
	in, e := decodeClientInfo(strings.NewReader(good))
	if e != nil || in.ClientName != "Firma Ż" || in.BusinessNumber != "00123" || in.MailingAddress.MailingName != "Firma" {
		t.Fatal(in, e)
	}
	for _, s := range []string{`{}`, strings.Replace(good, "Firma Ż", "", 1), strings.Replace(good, `"revision":"r1"`, `"revision":""`, 1), strings.Replace(good, `"revision":"r1"`, `"revision":"r1","namespaces":[]`, 1), good + `{}`, strings.Replace(good, `"00123"`, `"`+strings.Repeat("a", 101)+`"`, 1)} {
		if _, e := decodeClientInfo(strings.NewReader(s)); e == nil {
			t.Errorf("accepted %s", s)
		}
	}
}
func TestClientInfoClearAddresses(t *testing.T) {
	in, e := decodeClientInfo(strings.NewReader(`{"clientName":"A","physicalAddress":{},"mailingAddress":{},"revision":"r"}`))
	if e != nil {
		t.Fatal(e)
	}
	b, e := json.Marshal(in)
	if e != nil || !strings.Contains(string(b), `"mailingAddress":{`) {
		t.Fatal(string(b), e)
	}
}
