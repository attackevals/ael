# Vulnerable Externally-Facing Web Server For Victim Environment

The vulnerable web server will be deployed as part of the victim environment in
Scenario 2 to allow the adversary to gain initial access.
The web server will consist of two externally-facing components:
- NodeJS component vulnerable to CVE-2025-55182 (React2Shell) that serves the vulnerable React Server Component (RSC) on port 3000
- Apache Tomcat server that serves static files on port 8080
    - The Apache Tomcat component will have CGI scripts enabled, which will allow the adversary to deploy Perl-based webshells

The NodeJS app uses the following React and Next.js versions for the vulnerability:
- React: 19.1.1
- react-dom: 19.1.1
- Next.js: 15.3.0 (vulnerable to CVE-2025-66478)

### Tomcat Component Setup
Run as root:
```bash
# Install default JDK
apt update
apt install default-jdk

# Verify Java installation
java -version

# Set up dedicated Tomcat user
useradd -r -m -U -d /opt/tomcat -s /bin/bash tomcat
echo tomcat:W3BS3rv3rsROCK | chpasswd

# Download Apache Tomcat
wget https://archive.apache.org/dist/tomcat/tomcat-11/v11.0.21/bin/apache-tomcat-11.0.21.tar.gz
wget https://downloads.apache.org/tomcat/tomcat-11/v11.0.21/bin/apache-tomcat-11.0.21.tar.gz.sha512
sha512sum -c apache-tomcat-11.0.21.tar.gz.sha512

# Install Tomcat
mkdir /opt/tomcat
tar -xf apache-tomcat-11.0.21.tar.gz -C /opt/tomcat --strip-components=1
chown -R tomcat:tomcat /opt/tomcat
chmod +x /opt/tomcat/bin/*.sh

# Configure CGI For Tomcat
mkdir -p /opt/tomcat/webapps/cgi-enabled/WEB-INF/cgi
chown -R tomcat:tomcat /opt/tomcat/webapps/cgi-enabled

cat > /opt/tomcat/webapps/cgi-enabled/WEB-INF/web.xml << 'WEBXML'
<?xml version="1.0" encoding="UTF-8"?>
<web-app xmlns="https://jakarta.ee/xml/ns/jakartaee"
         xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"
         xsi:schemaLocation="https://jakarta.ee/xml/ns/jakartaee https://jakarta.ee/xml/ns/jakartaee/web-app_6_0.xsd"
         version="6.0">

    <servlet>
        <servlet-name>cgi</servlet-name>
        <servlet-class>org.apache.catalina.servlets.CGIServlet</servlet-class>
        <init-param>
            <param-name>executable</param-name>
            <param-value></param-value>
        </init-param>
        <init-param>
            <param-name>passShellEnvironment</param-name>
            <param-value>true</param-value>
        </init-param>
        <init-param>
            <param-name>debug</param-name>
            <param-value>0</param-value>
        </init-param>
        <init-param>
            <param-name>cgiPathPrefix</param-name>
            <param-value>WEB-INF/cgi</param-value>
        </init-param>
        <load-on-startup>5</load-on-startup>
    </servlet>

    <servlet-mapping>
        <servlet-name>cgi</servlet-name>
        <url-pattern>/cgi-bin/*</url-pattern>
    </servlet-mapping>
</web-app>
WEBXML
chown -R tomcat:tomcat /opt/tomcat/webapps/cgi-enabled
sed -i -e 's/<Context>/<Context privileged="true">/' /opt/tomcat/conf/context.xml

# Manually edit the cgi servlet definition in /opt/tomcat/conf/web.xml to uncomment it
# and ensure the cgiPathPrefix init-param value is set to WEB-INF/cgi
vim /opt/tomcat/conf/web.xml

# Install perl dependencies
apt install -y libcgi-pm-perl libtemplate-perl

# Configure Tomcat service
JAVA_HOME_PATH=$(readlink -f $(which java) | sed "s:/bin/java::")
cat > /etc/systemd/system/tomcat.service << SERVICEEOF
[Unit]
Description=Apache Tomcat 11
After=network.target

[Service]
Type=forking
User=tomcat
Group=tomcat
Environment=JAVA_HOME=$JAVA_HOME_PATH
Environment=CATALINA_HOME=/opt/tomcat
ExecStart=/opt/tomcat/bin/startup.sh
ExecStop=/opt/tomcat/bin/shutdown.sh
Restart=on-failure

[Install]
WantedBy=multi-user.target
SERVICEEOF

systemctl daemon-reload
systemctl enable tomcat
systemctl start tomcat
```
Check tomcat service status using: `service tomcat status`

CGI scripts will go in `/opt/tomcat/webapps/cgi-enabled/WEB-INF/cgi/` and can be accessed via `http://localhost:8080/cgi-enabled/cgi-bin/<script-name>`

Example `/opt/tomcat/webapps/cgi-enabled/WEB-INF/cgi/hello_world.sh`:
```bash
#!/bin/bash
echo "Content-type: text/plain"
echo ""
echo "Hello World"
```

## NodeJS Component Setup
Run as tomcat user:
```bash
mkdir /opt/nodejsapp
cp -R armory_castle/Resources/setup/VulnerableWebServer/app/ /opt/nodejsapp/app
cp armory_castle/Resources/setup/VulnerableWebServer/package* /opt/nodejsapp/
chown tomcat:tomcat -R /opt/nodejsapp

su tomcat

# Install dependencies for NodeJS
cd /opt/nodejsapp
npm install

# Build node JS
npm run build

# Start NodeJS component
npm start
```

### Vulnerability Notes
- Uses 'use server' functions
- Server action in `app/actions.js` provides the RSC endpoint
- Next.js bundles vulnerable react-server-dom-turbopack
