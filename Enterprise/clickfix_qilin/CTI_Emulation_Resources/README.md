# ClickFix / Qilin

## Adversary Overview

Adversaries have leveraged the ClickFix social engineering technique since late 2023, where victims are tricked into following a series of instructions masquerading as a legitimate human verification process, such as CAPTCHA. The end goal is to install malicious software on victim networks and systems, such as infostealers and remote access trojans. 

Notably, organizations such as Microsoft have observed compromised websites using the ClickFix attack vector to deliver Lumma, a malware-as-a-service infostealer that has been used by various financially-motivated adversaries. The Lumma infostealer can steal data from browsers, cryptocurrency wallets, and files of interest. The infostealer's evolution, complexity, and adaptable distribution network highlights the evolving nature of cybercrime and financially-motived threat actors.

By leveraging infostealers such as Lumma, initial access brokers can harvest and sell credentials to other threat actors, such as Qilin ransomware affiliates. Qilin, previously known as Agenda, is a ransomware-as-a-service (RaaS) group that has been active since 2022 and likely originates from Russia. The group typically uses a double-extortion method, where victim information is both encrypted and publicly leaked if the ransom is not paid. Through the RaaS model, the Qilin ransomware group distributes its tools and services to affiliates that attack organizations worldwide across various sectors. The ransomware itself was originally written in Golang, but later variants have been written in Rust. The ransomware primarily targets Windows machines, though Linux variants targeting VMware ESXi servers were discovered in late 2023.

## Key Adversary Report References

| Source ID | Report Links                                                                                                                                                                                                            |
|-----------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| 1         | [I am not a robot: ClickFix used to deploy StealC and Qilin](https://www.sophos.com/en-us/blog/i-am-not-a-robot-clickfix-used-to-deploy-stealc-and-qilin)                                                                                        |
| 2         | [Agenda Ransomware Deploys Linux Variant on Windows Systems Through Remote Management Tools and BYOVD Techniques](https://www.trendaisecurity.com/en-us/resources-insights/trendai-security-blog/agenda-ransomware-deploys-linux-variant-on-windows-systems)                                                                                  |
| 3         | [Lumma Stealer: Breaking down the delivery techniques and capabilities of a prolific infostealer](https://www.microsoft.com/en-us/security/blog/2025/05/21/lumma-stealer-breaking-down-the-delivery-techniques-and-capabilities-of-a-prolific-infostealer/)                                                      |
| 4         | [Fix the Click: Preventing the ClickFix Attack Vector](https://unit42.paloaltonetworks.com/preventing-clickfix-attack-vector/)                                                                                                                              |
| 5         | [Unmasking Lumma Stealer: Analyzing Deceptive Tactics with Fake CAPTCHA](https://blog.qualys.com/vulnerabilities-threat-research/2024/10/20/unmasking-lumma-stealer-analyzing-deceptive-tactics-with-fake-captcha)                                                   |
| 6         | [Lumma Stealer’s GitHub-Based Delivery Explored via Managed Detection and Response](https://www.trendmicro.com/en_us/research/25/a/lumma-stealers-github-based-delivery-via-mdr.html)                                                                                                                 |
| 7         | [Unmasking the Evolving Threat: A Deep Dive into the Latest Version of Lumma InfoStealer with Code Flow Obfuscation](https://www.trellix.com/blogs/research/a-deep-dive-into-the-latest-version-of-lumma-infostealer/)                                                                                               |
| 8         | [The Good, the Bad and the Ugly in Cybersecurity - Week 38 (2024)](https://www.sentinelone.com/blog/the-good-the-bad-and-the-ugly-in-cybersecurity-week-38-6/) |
| 9         | [Deceptive Cracked Software Spreads Lumma Variant on YouTube](https://www.fortinet.com/blog/threat-research/lumma-variant-on-youtube) |
| 10        | [Uncovering Qilin attack methods exposed through multiple cases](https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/) |
| 11        | [Qilin Ransomware Exploits TPwSav.sys Driver to Evade EDR Security Measures](https://cyberpress.org/qilin-ransomware-exploits-tpwsav-sys-driver/) |
| 12        | [Qilin ransomware caught stealing credentials stored in Google Chrome](https://www.sophos.com/en-us/blog/qilin-ransomware-caught-stealing-credentials-stored-in-google-chrome) |
| 13        | [Qilin Ransomware: Technical analysis, from initial access to beaconing](https://www.threatlocker.com/blog/qilin-raas-group-technical-analysis-from-initial-access-to-beaconing) |
| 14        | [HC3: Threat Profile Qilin, aka Agenda Ransomware](https://www.hhs.gov/sites/default/files/qilin-threat-profile-tlpclear.pdf) |
