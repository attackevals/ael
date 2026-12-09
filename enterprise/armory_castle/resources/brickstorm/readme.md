# BRICKSTORM

The BRICKSTORM component emulates BRICKSTORM, a cross platform backdoor written in Go.

## General
Once executed, BRICKSTORM will delay its execution by a static amount of time before beginning the initalization routine. After the delay timer expires, BRICKSTORM will first check for a specified environment variable to determine if it is running as a child process. If the specified variable is set, BRICKSTORM will continue its execution as normal. If the variable is not set, BRICKSTORM will check if it is running from a validated path, terminating its execution if it is not running from the correct directory. If the process path is correct, BRICKSTORM will copy itself to a specified file path, configure the necessary environment variables, and then execute the newly copied binary as a child process before terminating the parent execution.<sup>[2](https://cloud.google.com/blog/topics/threat-intelligence/ivanti-post-exploitation-lateral-movement),[6](https://www.cisa.gov/news-events/analysis-reports/ar25-338a)</sup>

BRICKSTORM is obfuscated using [Garble](https://github.com/burrowers/garble). See the `Build` section for specific build instructions.

## C2 Communications
BRICKSTORM communicates with the C2 server by sending an HTTPS upgrade request to the `/api` endpoint to establish a persistent WebSocket connection.<sup>[6](https://www.cisa.gov/news-events/analysis-reports/ar25-338a)</sup>. The initial request and subsequent reconnect requests include an MD5 hash of the compromised machine's host name in the `Authorization` header to serve as
the implant's UUID.

After the websocket connection is created, BRICKSTORM and the C2 server establish a nested TLS connection before performing a manual handshake. Once the second layer of TLS is established successfuly, BRICKSTORM will send a hard-coded string authentication key to the C2. Once the key is verified the C2 will respond with the following acknowledgement message: `{0xDF, 0xCC, 0xFE}` to which BRICKSTORM responds with: `{0xFE, 0xCC, 0xCC}`. If the authentication key or any acknowledgement messages do not match the expected, the connection will be closed and reattempted.

Once the manual handshake is completed successfully, BRICKSTORM multiplexes the connection to abstract new C2 sessions. This is done using [HashiCorp's Yamux library](https://github.com/hashicorp/yamux). BRICKSTORM acts as the listening server, and the BRICKSTORM C2 handler will act as the client.

Implant message bodies contain the following fields:
* `code`: represents the status of the request, see the table below for all code types
* `data`: represents task output if applicable
* `filebytes`: optional field; represents the bytes of the file exfiltrated via the Web Server Handler
* `fileinfo`: optional field; represents the output of the file command via the Web Server Handler

Server message bodies contain the following fields:
* `code`: represents the status of the request, see the table below for all code types
* `handler`: indicates the handler to route the command to, see the table below for all handler types
* `data`: optional field; represents any args required for the command
* `endpoint`: optional field; represents the desired internal server endpoint for web server commands
* `filepath`: optional field; represents the file path for web server file commands
* `append`: optional field; "yes" or "no" arg indicating if file ingress should append to existing file for web server file commands
* `offset`: optional field; int indicating if file exfil should begin at specific offset for web server file commands, default is 0

| Code | Description |
| ---- | ----------- |
| 200 | Success |
| 500 | Error |

| Handler | Description |
| ------- | ----------- |
| 100 | Heartbeat / Task Request |
| 92 | Web Server Handler |
| 15 | Shell Exec |
| 20 | Process (OS) Exec |

## Web Server Handler
Once C2 comms have been established, BRICKSTORM will create a legitimate appearing web server with hidden API endpoints. The API supports browsing, uploading,
downloading, creating, deleting, and manipulating files and folders on the victim's system.<sup>[2](https://cloud.google.com/blog/topics/threat-intelligence/ivanti-post-exploitation-lateral-movement),[5](https://blog.nviso.eu/wp-content/uploads/2025/04/NVISO-BRICKSTORM-Report.pdf),[6](https://www.cisa.gov/news-events/analysis-reports/ar25-338a)</sup>

The API consists of the following file management endpoints:

| Endpoint | Request Type | Description |
| -------- | ------------ | ----------- |
| /api/file/list-dir | POST | List the contents of a directory on the compromised system. The directory is defined through the posted `{"name":"..."}` request. |
| /api/file/get-file | POST | Exfils a file from the compromised system. The path and offset are defined through the posted `{"path":"...","offset":...}` request. |
| /api/file/delete-dir | POST | Delete a directory on the compromised system. The directory is defined through the posted `{"name":"..."}` request. |
| /api/file/delete-file | POST | Delete a file on the compromised system. The file is defined through the posted `{"name":"..."}` request. |
| /api/file/mkdir | POST | Create a directory on the compromised system. The directory is defined through the posted `{"name":"..."}` request. |
| /api/file/put-file | POST | Downloads a file onto the compromised system. The file path is defined through the posted `Content-Type` header, an append flag is set via the `Append` header, and the file data is supplied in the POST request body. |

## Command Execution Handler
BRICKSTORM supports the ability to run commands on the victim host using `/bin/sh/` or calls to OS.<sup>[2](https://cloud.google.com/blog/topics/threat-intelligence/ivanti-post-exploitation-lateral-movement),[6](https://www.cisa.gov/news-events/analysis-reports/ar25-338a)</sup>

## Logging
BRICKSTORM will log basic debugging and execution information to the `logs.txt` file in the current working directory.

Log messages are encrypted by default using AES-256-CTR and then base64-encoded.
The encryption key used is: `6b9e21766a7e37e7a145b98d1015eb6bb3776a2e913076393c35040bb2ac5304`, and a randomly generated 16-byte IV is prepended to each ciphertext prior to base64 encoding.

To decrypt the logs, use the log decryptor Python utility:
```bash
python3 aes_base64_log_decryptor.py -i /path/to/log -o /path/to/output --aes-256-ctr -k 6b9e21766a7e37e7a145b98d1015eb6bb3776a2e913076393c35040bb2ac5304 
```

## Build
* From the BRICKSTORM directory, install the dependencies:
```
go install
```

* Build the binary
```
go build -o brickstorm .
```

* Build the binary using Garble
```
garble -literals -seed=<garble seed> build -o brickstorm .
```

### Dependencies
- `Golang` version `1.13.5` or later
- `Garble` version `0.16.0` or later

### Third-Party Libraries
The project leverages the following third party libraries/projects:
 - [garble](https://github.com/burrowers/garble)
 - [mux](https://github.com/gorilla/mux)
 - [yamux](https://github.com/hashicorp/yamux)
 - [websocket](https://github.com/gorilla/websocket)
 - [shlex](https://github.com/google/shlex)

## CTI
1. https://cloud.google.com/blog/topics/threat-intelligence/brickstorm-espionage-campaign
2. https://cloud.google.com/blog/topics/threat-intelligence/ivanti-post-exploitation-lateral-movement
3. https://www.crowdstrike.com/en-us/blog/warp-panda-cloud-threats/
4. https://www.picussecurity.com/resource/blog/brickstorm-malware-unc5221-targets-tech-and-legal-sectors-in-the-united-states
5. https://blog.nviso.eu/wp-content/uploads/2025/04/NVISO-BRICKSTORM-Report.pdf
6. https://www.cisa.gov/news-events/analysis-reports/ar25-338a
7. https://www.resecurity.com/blog/article/f5-big-ip-source-code-leak-tied-to-state-linked-campaigns-using-brickstorm-backdoor
