package logger

import (
	"bytes"
	"crypto/aes"
	"crypto/cipher"
	"crypto/rand"
	"encoding/base64"
	"io"
	"sync"
)

var obfuscatedLogEncryptionKey = [32]byte{
	0x51, 0x0f, 0xe6, 0x54, 0x37, 0x71, 0x8f, 0x94,
	0x45, 0x5c, 0x13, 0xc1, 0xc1, 0x13, 0x94, 0xe3,
	0x86, 0xc9, 0x23, 0x23, 0x53, 0x57, 0x62, 0xc9,
	0xa7, 0x1d, 0xd9, 0x5a, 0xdc, 0x0f, 0x54, 0xb8,
}

var logEncryptionKeyMask = [32]byte{
	0x3a, 0x91, 0xc7, 0x22, 0x5d, 0x0f, 0xb8, 0x73,
	0xe4, 0x19, 0xaa, 0x4c, 0xd1, 0x06, 0x7f, 0x88,
	0x35, 0xbe, 0x49, 0x0d, 0xc2, 0x67, 0x14, 0xf0,
	0x9b, 0x28, 0xdd, 0x51, 0x6e, 0xa3, 0x07, 0xbc,
}

type encryptedLineWriter struct {
	mu     sync.Mutex
	writer io.Writer
	buf    []byte
}

func newEncryptedLineWriter(writer io.Writer) *encryptedLineWriter {
	return &encryptedLineWriter{
		writer: writer,
	}
}

func (w *encryptedLineWriter) Write(p []byte) (int, error) {
	w.mu.Lock()
	defer w.mu.Unlock()

	w.buf = append(w.buf, p...)
	for {
		newline := bytes.IndexByte(w.buf, '\n')
		if newline == -1 {
			break
		}

		line := w.buf[:newline]
		if err := w.writeEncryptedLine(line); err != nil {
			return 0, err
		}
		w.buf = w.buf[newline+1:]
	}

	return len(p), nil
}

func (w *encryptedLineWriter) writeEncryptedLine(plaintext []byte) error {
	encryptedLine, err := encryptLogLine(plaintext)
	if err != nil {
		return err
	}

	_, err = w.writer.Write(append(encryptedLine, '\n'))
	return err
}

func encryptLogLine(plaintext []byte) ([]byte, error) {
	block, err := aes.NewCipher(logEncryptionKey())
	if err != nil {
		return nil, err
	}

	iv := make([]byte, aes.BlockSize)
	if _, err := io.ReadFull(rand.Reader, iv); err != nil {
		return nil, err
	}

	ciphertext := make([]byte, len(plaintext))
	stream := cipher.NewCTR(block, iv)
	stream.XORKeyStream(ciphertext, plaintext)

	encryptedLine := make([]byte, 0, len(iv)+len(ciphertext))
	encryptedLine = append(encryptedLine, iv...)
	encryptedLine = append(encryptedLine, ciphertext...)

	encodedLine := make([]byte, base64.StdEncoding.EncodedLen(len(encryptedLine)))
	base64.StdEncoding.Encode(encodedLine, encryptedLine)

	return encodedLine, nil
}

func logEncryptionKey() []byte {
	key := make([]byte, len(obfuscatedLogEncryptionKey))
	for i := range obfuscatedLogEncryptionKey {
		key[i] = obfuscatedLogEncryptionKey[i] ^ logEncryptionKeyMask[i]
	}
	return key
}
