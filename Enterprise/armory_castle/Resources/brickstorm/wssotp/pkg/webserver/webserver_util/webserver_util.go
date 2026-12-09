package webserver_util

import (
	"bytes"
	"encoding/json"
	"fmt"

	"brickstorm/logger"
)

const (
	RESP_SUCCESS_CODE   = 200
	RESP_STATUS_FAILURE = 500
	CMD_SUCCESS_MSG     = "ok"
)

// Response struct for standard data response
type DataResponse struct {
	Code int    `json:"code"`
	Data string `json:"data"`
}

// Response struct for file info response
type FileInfoResponse struct {
	Code     int      `json:"code"`
	FileInfo []string `json:"fileinfo"`
}

func CreateBarebonesErrorJsonStr(errorMsg string) []byte {
	return []byte(fmt.Sprintf("{\"status\": %d,\"data\": %s}", RESP_STATUS_FAILURE, errorMsg))
}

// Helper function to manually marshal JSON without HTML encoding (avoid HTML encoding &, <, >) and with indent len of 2
func JsonMarshalIndentNoHtmlEncode(v any) ([]byte, error) {
	buffer := &bytes.Buffer{}
	encoder := json.NewEncoder(buffer)
	encoder.SetEscapeHTML(false)
	encoder.SetIndent("", "  ")
	err := encoder.Encode(v)
	if err != nil {
		return nil, err
	}
	return buffer.Bytes(), err
}

// Creates formatted JSON response for string-based response messages
func CreateDataResponseJSON(code int, data string) []byte {
	resp := DataResponse{
		Code: code,
		Data: data,
	}
	encodedResp, err := JsonMarshalIndentNoHtmlEncode(resp)
	if err != nil {
		errorMsg := fmt.Sprintf("Failed to marshal API data response as JSON: %s", err.Error())
		logger.Error(errorMsg)
		return CreateBarebonesErrorJsonStr(errorMsg)
	}
	return encodedResp
}

// Creates formatted JSON response for file info-based response messages
func CreateFileInfoResponseJSON(code int, fileInfo []string) []byte {
	resp := FileInfoResponse{
		Code:     code,
		FileInfo: fileInfo,
	}
	encodedResp, err := JsonMarshalIndentNoHtmlEncode(resp)
	if err != nil {
		errorMsg := fmt.Sprintf("Failed to marshal API file info response as JSON: %s", err.Error())
		logger.Error(errorMsg)
		return CreateBarebonesErrorJsonStr(errorMsg)
	}
	return encodedResp
}
