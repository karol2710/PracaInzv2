package main

import (
	"encoding/json"
	"errors"
	"fmt"
	"io"
	"strings"
	"unicode/utf8"
)

type clientInfoAddress struct {
	Country         string `json:"country"`
	City            string `json:"city"`
	Street          string `json:"street"`
	BuildingNumber  string `json:"buildingNumber"`
	ApartmentNumber string `json:"apartmentNumber"`
	PostalCode      string `json:"postalCode"`
	MailingName     string `json:"mailingName"`
}
type clientInfoInput struct {
	ClientName      string             `json:"clientName"`
	BusinessNumber  string             `json:"businessNumber"`
	EmailAddress    string             `json:"emailAddress"`
	PhoneNumber1    string             `json:"phoneNumber1"`
	PhoneNumber2    string             `json:"phoneNumber2"`
	PhoneNumber3    string             `json:"phoneNumber3"`
	PhysicalAddress *clientInfoAddress `json:"physicalAddress"`
	MailingAddress  *clientInfoAddress `json:"mailingAddress"`
	Revision        string             `json:"revision"`
}

func decodeClientInfo(r io.Reader) (clientInfoInput, error) {
	var in clientInfoInput
	d := json.NewDecoder(r)
	d.DisallowUnknownFields()
	if e := d.Decode(&in); e != nil {
		return in, errors.New("Invalid client information JSON")
	}
	if d.Decode(new(any)) != io.EOF {
		return in, errors.New("Expected one JSON object")
	}
	return in, validateClientInfo(&in)
}
func validateClientInfo(in *clientInfoInput) error {
	if in.PhysicalAddress == nil || in.MailingAddress == nil || in.Revision == "" || len(in.Revision) > 128 {
		return errors.New("Both addresses and revision are required")
	}
	type field struct {
		name  string
		value *string
		max   int
	}
	fields := []field{{"Client name", &in.ClientName, 200}, {"Business number", &in.BusinessNumber, 100}, {"Email address", &in.EmailAddress, 255}, {"Phone 1", &in.PhoneNumber1, 40}, {"Phone 2", &in.PhoneNumber2, 40}, {"Phone 3", &in.PhoneNumber3, 40}}
	for _, a := range []*clientInfoAddress{in.PhysicalAddress, in.MailingAddress} {
		fields = append(fields, field{"Country", &a.Country, 100}, field{"City", &a.City, 150}, field{"Street", &a.Street, 200}, field{"Building number", &a.BuildingNumber, 30}, field{"Apartment number", &a.ApartmentNumber, 30}, field{"Postal code", &a.PostalCode, 30}, field{"Mailing name", &a.MailingName, 200})
	}
	for _, f := range fields {
		*f.value = strings.TrimSpace(*f.value)
		if !utf8.ValidString(*f.value) || strings.ContainsRune(*f.value, 0) || utf8.RuneCountInString(*f.value) > f.max {
			return fmt.Errorf("Invalid %s (maximum %d characters)", f.name, f.max)
		}
	}
	if in.ClientName == "" {
		return errors.New("Client name is required")
	}
	if in.PhysicalAddress.MailingName != "" {
		return errors.New("Mailing name belongs to the mailing address")
	}
	return nil
}
