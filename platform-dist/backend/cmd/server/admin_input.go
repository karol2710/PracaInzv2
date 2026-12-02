package main

import (
	"strings"
	"unicode"
	"unicode/utf8"
)

type adminInput struct {
	Login    string `json:"login"`
	Password string `json:"password"`
}

func validAdminInput(in adminInput, create bool) bool {
	if !utf8.ValidString(in.Login) || utf8.RuneCountInString(in.Login) < 1 || utf8.RuneCountInString(in.Login) > 100 || strings.IndexFunc(in.Login, unicode.IsControl) >= 0 {
		return false
	}
	if in.Password == "" {
		return !create
	}
	return utf8.ValidString(in.Password) && utf8.RuneCountInString(in.Password) >= 12 && len(in.Password) <= 1024
}
