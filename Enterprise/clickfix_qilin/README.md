# ClickFix/Qilin Scenario

[![License](https://img.shields.io/badge/License-Apache_2.0-blue.svg)](https://opensource.org/licenses/Apache-2.0)

Based on open-source intelligence, the MITRE ATT&CK&reg; Evaluations team
created the ClickFix/Qilin scenario leveraging techniques seen in operations
in the wild. The scenario was designed based on tools, resources, and
intelligence available at the time.

## Adversary Overview

## Quick Links

### Resources

The [Resources Folder](./Resources/) contains the emulated software source
code.

All other pre-built executables have been removed. To rebuild the binaries,
follow the documentation for the respective binary.

The Qilin ransomware has been defanged (encryption/decryption features removed) for public release, and
requires those features to be implemented for proper build and usage.

### Emulation Key Software 💻

- [ClickFix](./Resources/ClickFix)
- [Lumma Infostealer](./Resources/lumma)
- [Qilin Ransomware](./Resources/qilin)
- [Credential Access Tools](./Resources/step4_cred_access)

This scenario uses certain third-party binaries as embedded payloads or during the scenario:
- [PsExec](https://learn.microsoft.com/en-us/sysinternals/downloads/psexec): to be saved as `Resources/qilin/assets/psexec.exe`
- [NetPass](https://www.nirsoft.net/utils/network_password_recovery.html): to be saved as `Resources/step4_cred_access/netpass.exe`
- [NstBasic.exe](https://www.netscantools.com/nstbasicmain.html): to be saved as `Resources/step4_cred_access/NstBasic.exe`
- [WebBrowserPassView.exe](https://www.nirsoft.net/utils/web_browser_password.html): to be saved as `Resources/step4_cred_access/WebBrowserPassView.exe`
- `sqlite3.dll`: to be saved as `Resources/step4_cred_access/sqlite3.dll`

### Scenario Walkthrough

- [ClickFix/Qilin Scenario Overview](./CTI_Emulation_Resources/ClickFix_Qilin_Scenario_Overview.md):
Overview of the ClickFix/Qilin scenario
- [ClickFix/Qilin Emulation Plan](./Emulation_Plan/ClickFix_Qilin_Scenario.md):
Step by step walkthrough of the ClickFix/Qilin red team emulation plan

## Acknowledgements

We would like to formally thank the people that contributed to the content,
review, and format of this document. This includes the MITRE ATT&CK and MITRE
ATT&CK Evaluations teams, the organizations and people that provided public
intelligence and resources, and those organizations that
participated in the community cyber threat intelligence contribution process.

## Connect with us 🗨️

We 💖 feedback! Let us know how using ATT&CK Evaluation results has helped you and what we can do better.

- Email: <evals@mitre-engenuity.org>
- Twitter: <https://twitter.com/MITREengenuity>
- LinkedIn: <https://www.linkedin.com/company/mitre-engenuity/>

## Liability / Responsible Usage

This content is only to be used with appropriate prior, explicit authorization
for the purposes of assessing security posture and/or research.

## Notice

© 2026 MITRE Engenuity. Approved for Public Release. Document number 26-2680.

Licensed under the Apache License, Version 2.0 (the "License"); you may not
use this file except in compliance with the License. You may obtain a copy of
the License at

<http://www.apache.org/licenses/LICENSE-2.0>

Unless required by applicable law or agreed to in writing, software distributed
under the License is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
CONDITIONS OF ANY KIND, either express or implied. See the License for the
specific language governing permissions and limitations under the License.

This project makes use of ATT&CK®

[ATT&CK Terms of Use](https://attack.mitre.org/resources/terms-of-use/)
