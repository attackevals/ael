package exec

import (
	"errors"
	"os/exec"

	"github.com/google/shlex"
)

/*
RunShellCommand

	About:
		Executes shell commands on the compromised system using /bin/sh. Takes the command string as input.
	MITRE ATT&CK Techniques:
		T1059.004: Command and Scripting Interpreter: Unix Shell
	CTI:
		https://www.cisa.gov/news-events/analysis-reports/ar25-338a
		https://cloud.google.com/blog/topics/threat-intelligence/ivanti-post-exploitation-lateral-movement
*/
func RunShellCommand(cmdStr string) (string, error) {
	if cmdStr == "" {
		return "", errors.New("empty command string provided")
	}
	cmd := exec.Command("/bin/sh", "-c", cmdStr)
	output, err := cmd.CombinedOutput()
	return string(output), err
}

/*
RunCommandNoContext

	About:
		Executes commands on compromised system without using explicit security context. Takes the command
		string as input and splits it to create the command inputs.
	MITRE ATT&CK Techniques:
		T1059: Command and Scripting Interpreter
	CTI:
		https://www.cisa.gov/news-events/analysis-reports/ar25-338a
		https://cloud.google.com/blog/topics/threat-intelligence/ivanti-post-exploitation-lateral-movement
*/
func RunCommandNoContext(cmdStr string) (string, error) {
	if cmdStr == "" {
		return "", errors.New("empty command string provided")
	}
	cmdParts, err := shlex.Split(cmdStr)
	if err != nil {
		return "", err
	}

	cmd := exec.Command(cmdParts[0], cmdParts[1:]...)
	output, err := cmd.CombinedOutput()
	return string(output), err
}
