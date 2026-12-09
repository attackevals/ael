// +build !prot

package main

import "time"

const (
	INITIATION_VAR_NAME = "NET5"
	DESIRED_DIR_PATH    = "/etc/sysconfig"
	COPY_FILE_PATH      = "/opt/vmware/bin/vami-lighttpd"

	DELAY_EXECUTION_WAIT = 10 * time.Minute
)
