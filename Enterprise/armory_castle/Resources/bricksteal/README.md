# BRICKSTEAL SERVLET FILTER

This malicious Apache Tomcat servlet filter emulates BRICKSTEAL, a malicious Java Servlet filter used to intercept and steal credentials from vCenter web authentication.<sup>[1](https://cloud.google.com/blog/topics/threat-intelligence/brickstorm-espionage-campaign),[2](https://www.picussecurity.com/resource/blog/brickstorm-malware-unc5221-targets-tech-and-legal-sectors-in-the-united-states)</sup>

In the detections scenario, the filter is installed as `SsoDebuggerFilter` with the Java class `com.vcenterutil.SsoDebuggerFilter` and listens on the `/websso/SAML2/SSO/*` URI for web credentials using CastleAuthorization.<sup>[1](https://cloud.google.com/blog/topics/threat-intelligence/brickstorm-espionage-campaign),[2](https://www.picussecurity.com/resource/blog/brickstorm-malware-unc5221-targets-tech-and-legal-sectors-in-the-united-states)</sup>

The filter source code itself does not specify which URI to listen on - this is set in the detections scenario by modifying the `/var/lib/sso/webapps/ROOT/WEB-INF/web.xml` file in the target Tomcat installation to add the following filter settings:
```xml
<filter>
  <filter-name>SsoDebuggerFilter</filter-name>
  <filter-class>com.vcenterutil.SsoDebuggerFilter</filter-class>
</filter>
<filter-mapping>
  <filter-name>SsoDebuggerFilter</filter-name>
  <url-pattern>/websso/SAML2/SSO/*</url-pattern>
</filter-mapping>
```

The project consists of Java [source code](./com/vcenterutil/SsoDebuggerFilter.java) and required JAR files used to build the malicious servlet filter JAR. The required JAR files were taken from the target vCenter installation and must be updated if a different version of vCenter is targeted:
- `servlet-api-2.5.jar`
- `spring-web-5.2.22.RELEASE.jar`

The Bricksteal Java Servlet filter was designed to be compatible with Java 8 and was tested in vCenter version: `VMware VirtualCenter 8.0.2 build-22385739`.

## Usage
While the threat actor originally deployed the malicious servlet filter in memory to avoid editing files on disk and restarting vCenter services,<sup>[1](https://cloud.google.com/blog/topics/threat-intelligence/brickstorm-espionage-campaign),[2](https://www.picussecurity.com/resource/blog/brickstorm-malware-unc5221-targets-tech-and-legal-sectors-in-the-united-states)</sup> the detections scenario adopts a modified approach:
- Save the malicious JAR to `/var/lib/sso/webapps/ROOT/WEB-INF/lib/SsoDebuggerFilter.jar`
- Modify `/var/lib/sso/webapps/ROOT/WEB-INF/web.xml` to install the filter on next startup
- Restart the vCenter Secure Token Service to trigger the updated filter settings:
```bash
vmon-cli --restart sts
```
- View harvested credentials in `/storage/log/vmware/sso/tomcat/localhost.log`

## Logging
At startup, the filter will log the following message in plaintext to the filter context log file (`/storage/log/vmware/sso/tomcat/localhost.log` in the detections scenario environment):
```
[SsoDebuggerFilter] Initialized
```

Harvested credentials are also logged in plaintext to the same log file. 

## Build
The malicious servlet filter JAR can be built manually by running the following from the main component directory:
```bash
javac -cp "servlet-api-2.5.jar:spring-web-5.2.22.RELEASE.jar" --release 8 com/vcenterutil/SsoDebuggerFilter.java
jar cvf SsoDebuggerFilter.jar com/vcenterutil/SsoDebuggerFilter.class 
```

### Dependencies
- Java 8
- `servlet-api-2.5.jar` from the target vCenter environment (SHA256: `C658EA360A70FAEEADB66FB3C90A702E4142A0AB7768F9AE9828678E0D9AD4DC`)
- `spring-web-5.2.22.RELEASE.jar` from the target vCenter environment (SHA256: `E3DCC87873FEA06FFBD3FB4A7D0FD23F3F3A52E438196A169E73D8AA86E82C8A`)

Note: if targeting a different version of vCenter, the corresponding JAR files may need to be changed

## CTI
1. https://cloud.google.com/blog/topics/threat-intelligence/brickstorm-espionage-campaign
2. https://www.picussecurity.com/resource/blog/brickstorm-malware-unc5221-targets-tech-and-legal-sectors-in-the-united-states
