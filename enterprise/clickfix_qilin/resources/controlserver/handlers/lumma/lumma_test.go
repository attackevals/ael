package lumma

import (
    "encoding/base64"
    "net/http"
    "os"
    "path/filepath"
    "testing"

    "attackevals.mitre-engenuity.org/control_server/config"
    "attackevals.mitre-engenuity.org/control_server/handlers/handler_util"
    "attackevals.mitre-engenuity.org/control_server/restapi/restapi_test_util"
    "attackevals.mitre-engenuity.org/control_server/util/test_util"
    "attackevals.mitre-engenuity.org/control_server/util"  
)

const (
    REST_API_LISTEN_HOST = "127.0.0.1:10013"
    BASE_URL             = "http://127.0.0.1:10014/api"
)

var testConfigEntry = config.HandlerConfigEntry{
    "host": "127.0.0.1",
    "port": 10014,
}

var (
    TEST_CONFIG_PATH string
)

func init() {
    cwd, _ := os.Getwd()
    os.Chdir("../../")
    defer os.Chdir(cwd)
    util.SetRootDirectories()
    
    TEST_CONFIG_PATH = filepath.Join(util.ProjectRoot, "handlers", "lumma", "configs", "test_lumma_id.json")
}

// Generate Lumma handler using the mock function wrappers
func generateMockLummaHandler() *LummaHandler {
    mockFuncHandles := &WrappedFuncHandles{
        randBytesGetter: handler_util.MockGetRandomBytes,
    }
    return LummaHandlerFactory(mockFuncHandles)
}

// Starts the RestAPI, generates the handler, and returns teardown function
func setupTest(t *testing.T) (*LummaHandler, func(t *testing.T)) {
    // Set up REST API server
    restapi_test_util.StartRestApiServer(t, "", REST_API_LISTEN_HOST, nil)

    // create and start mock handler
    handler := generateMockLummaHandler()
    test_util.StartHandlerForUnitTest(t, handler, REST_API_LISTEN_HOST, testConfigEntry)

    return handler, func(t *testing.T) {
        restapi_test_util.StopRestApiServer()
        test_util.StopHandlerForUnitTest(t, handler)
    }
}

func TestParameterChecks(t *testing.T) {
    _, teardownTest := setupTest(t)
    defer teardownTest(t)
    
    // Test blank UID
    data := []byte("uid=&cid=0")
    test_util.SendPostAndCheckResponse(t, BASE_URL, "application/x-www-form-urlencoded", nil, data, SERVER_ERR_MSG, http.StatusBadRequest)
    
    // Test missing UID field
    data = []byte("something=thing&cid=0")
    test_util.SendPostAndCheckResponse(t, BASE_URL, "application/x-www-form-urlencoded", nil, data, SERVER_ERR_MSG, http.StatusBadRequest)
}

// Test getting config
func TestHandleGetConfig(t *testing.T) {
    _, teardownTest := setupTest(t)
    defer teardownTest(t)

    // Register session - must respond with test config
    expectedConfigBytes, err := os.ReadFile(TEST_CONFIG_PATH)
    if err != nil {
        t.Fatal(err.Error())
    }
    expected_key := []byte{1, 1, 1, 1}
    buf := make([]byte, len(expectedConfigBytes) + len(expected_key))
    for i := range expected_key {
        buf[i] = expected_key[i]
    }
    for i := range expectedConfigBytes {
        buf[i+len(expected_key)] = expectedConfigBytes[i] ^ 0x1
    }
    
    data := []byte("uid=test_lumma_id&cid=")
    test_util.SendPostAndCheckResponse(t, BASE_URL, "application/x-www-form-urlencoded", nil, data, base64.StdEncoding.EncodeToString(buf), http.StatusOK)
}

