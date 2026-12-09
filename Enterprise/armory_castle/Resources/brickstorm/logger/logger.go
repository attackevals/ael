package logger

import (
	"io"
	"log"
	"os"
)

var (
	fileToLog string = "logs.txt"

	debugLogger   *log.Logger
	infoLogger    *log.Logger
	successLogger *log.Logger
	warningLogger *log.Logger
	errorLogger   *log.Logger
	fatalLogger   *log.Logger

	debugPrefix   string = "  [DEBUG] "
	infoPrefix    string = "   [INFO] "
	successPrefix string = "[SUCCESS] "
	warningPrefix string = "[WARNING] "
	errorPrefix   string = "  [ERROR] "
	fatalPrefx    string = "  [FATAL] "
)

func SetLogs(fileToLog string) {
	logFile, err := os.OpenFile(fileToLog, os.O_CREATE|os.O_APPEND|os.O_RDWR, 0666)
	if err != nil {
		panic(err)
	}

	// Logs encrypted with AES-256-CTR, key will be XOR'd at runtime
	// Key: 6b9e21766a7e37e7a145b98d1015eb6bb3776a2e913076393c35040bb2ac5304
	encryptedLogFile := newEncryptedLineWriter(logFile)
	encryptedStdoutAndLogFile := io.MultiWriter(newEncryptedLineWriter(os.Stdout), encryptedLogFile)
	encryptedStderrAndLogFile := io.MultiWriter(newEncryptedLineWriter(os.Stderr), encryptedLogFile)

	debugLogger = log.New(encryptedStderrAndLogFile, debugPrefix, log.Ldate|log.Ltime)
	infoLogger = log.New(encryptedStdoutAndLogFile, infoPrefix, log.Ldate|log.Ltime)
	successLogger = log.New(encryptedStdoutAndLogFile, successPrefix, log.Ldate|log.Ltime)
	warningLogger = log.New(encryptedStdoutAndLogFile, warningPrefix, log.Ldate|log.Ltime)
	errorLogger = log.New(encryptedStderrAndLogFile, errorPrefix, log.Ldate|log.Ltime)
	fatalLogger = log.New(encryptedStderrAndLogFile, fatalPrefx, log.Ldate|log.Ltime)

}

// init initializes each logger with its destination, prefix, and flags
func init() {
	SetLogs(fileToLog)
}

// Debug prints debug messages to standard err
func Debug(a ...interface{}) {
	debugLogger.Println(a...)
}

// Info prints informational messages to standard out
func Info(a ...interface{}) {
	infoLogger.Println(a...)
}

// Success prints success messages to standard out
func Success(a ...interface{}) {
	successLogger.Println(a...)
}

// Warning prints warning messages, such as "are you sure" prompts
func Warning(a ...interface{}) {
	warningLogger.Println(a...)
}

// Error prints error messages to standard err
func Error(a ...interface{}) {
	errorLogger.Println(a...)
}

// Fatal prints error messages to standard out and then exits the program
func Fatal(a ...interface{}) {
	fatalLogger.Println(a...)
	os.Exit(1)
}
