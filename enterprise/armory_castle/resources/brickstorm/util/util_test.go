package util

import (
	"crypto/md5"
	"encoding/hex"
	"io/ioutil"
	"os"
	"testing"
)

const (
	TEST_COPY_FILE_PATH = "/tmp/test_brickstorm"
)

func TestCopySelf(t *testing.T) {
	// get self md5 hash
	selfPath, err := os.Executable()
	if err != nil {
		t.Fatal(err.Error())
	}
	selfData, err := ioutil.ReadFile(selfPath)
	if err != nil {
		t.Fatal(err.Error())
	}
	h := md5.Sum(selfData)
	selfHash := hex.EncodeToString(h[:])

	//remove the file if it already exists to get fresh hash
	_ = os.Remove(TEST_COPY_FILE_PATH)

	//call copySelf and get copied file hash
	err = CopySelf(TEST_COPY_FILE_PATH)
	if err != nil {
		t.Fatal(err.Error())
	}
	defer os.Remove(TEST_COPY_FILE_PATH)

	copiedData, err := ioutil.ReadFile(TEST_COPY_FILE_PATH)
	if err != nil {
		t.Fatal(err.Error())
	}

	CheckMD5Hash(t, copiedData, selfHash)
}

// Calculates the MD5 hash for the provided buffer, compares it to the provided expected hash, and terminates the
// calling test upon hash mismatch
func CheckMD5Hash(t *testing.T, buf []byte, expectedHash string) {
	h := md5.Sum(buf)
	actualHash := hex.EncodeToString(h[:])
	if actualHash != expectedHash {
		t.Fatalf("Expected equality between left and right. Left: %v; Right: %v", actualHash, expectedHash)
	}
}
