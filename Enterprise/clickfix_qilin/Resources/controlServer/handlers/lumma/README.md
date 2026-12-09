# Lumma Infostealer HTTP Handler

The Lumma Infostealer HTTP(S) Handler functions as the server-side counterpart to the Lumma infostealer, and communicates with it over HTTP(S). 
The handler is configured to do the following:

- respond to configuration requests from the infostealer
- handle exfiltrated files from the infostealer

## Components

The handler consists of an HTTP listener that listens on a specified address/port for HTTP(S) POST requests.

All POST requests must contain the following parameter(s) in the body:
- `uid`: this represents the client/operator (user) ID for the infostealer session.

The following parameters are optional:
- `pid`: used when exfiltrating data to identify the data source. A value of 1 means that the data comes from the main Lumma process.
- `cid`: identifies additional features for the existing infostealer session

The parameters must be URL-encoded in the POST body like so:
```
uid=<uid_value>&cid=[<cid_value>]&pid=[<pid_value>]
```

If no `pid` value is provided, the C2 handler interprets this as a configuration request and will respond with a JSON blob containing the configuration data
for the infostealer to use. The C2 handler determines the configuration to send by looking at the `uid` value for the request and sending the corresponding JSON file
located in the `configs` subdirectory.

If a `pid` value is provided, the C2 handler interprets this as submitting exfiltrated data chunks and will process them accordingly.


## Encryption
The handler supports SSL/TLS for HTTPS requests. To enable this, set `https` to `true` and provide `cert_file` and `key_file` values in the C2 configuration YAML file.

Any configuration data sent to the infostealer clients are XOR-encrypted and base64-encoded.

## Usage

### Building

To build the control server binary, run the following command from the `evalsC2server` directory:

```
go build -o controlServer main.go
```

### Configuration

To enable and configure the Lumma handler within the control server, provide a `lumma` entry in your handler configuration YAML file (see example below). Adjust the host and port values as necessary.

Example (HTTP):
```
lumma:
  host: 10.100.0.70
  port: 8080
  enabled: true
```

Example (HTTPS):
```
lumma:
  host: 10.100.0.70
  port: 8080
  enabled: true
  cert_file: config/lumma_det.pem
  key_file: config/lumma_det.key
  https: true
```

Run the `controlServer` binary as `sudo` and monitor the output to see Lumma handler updates. Ex:

```
sudo ./controlServer -c ./config/your_handler_config.yml
```

### Testing

Unit tests for the Lumma TCP handler are available in the `lumma_test.go` file. To run these tests, run the following command from the `evalsC2server` directory:

```
sudo go test ./...
```

To run only a single test, navigate to the `evalsC2server\handlers\lumma` directory and run:

```
sudo go test -run NameOfTestFunction
```

### Tasking
Tasking is provided through the configuration JSON that is sent to the requesting infostealer session. Tasking is not performed manually by operators.

## CTI References

1. https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/
2. https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/
3. https://securityscorecard.com/wp-content/uploads/2024/01/Whitepaper-Revisiting-Heavens-Gate-With-Lumma-Stealer.pdf
4. https://www.trendmicro.com/en_us/research/25/k/lumma-stealer-browser-fingerprinting.html
5. https://outpost24.com/blog/lummac2-anti-sandbox-technique-trigonometry-human-detection/

