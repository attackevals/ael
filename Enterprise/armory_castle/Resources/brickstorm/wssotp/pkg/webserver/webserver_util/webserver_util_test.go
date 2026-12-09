package webserver_util

import "testing"

func TestJsonMarshalIndentNoHtmlEncode(t *testing.T) {
	toEncode := DataResponse{
		Code: 200,
		Data: "&<test encode>\ns",
	}
	want := `{
  "code": 200,
  "data": "&<test encode>\ns"
}
`

	encoded, err := JsonMarshalIndentNoHtmlEncode(toEncode)
	if err != nil {
		t.Fatal(err)
	}

	if want != string(encoded) {
		t.Fatalf("Expected equality between left and right. Left: %v; Right: %v", want, string(encoded))
	}
}
