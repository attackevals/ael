---
tags: [infrastructure, enterprise2026, cloud, diagram, networking, hosts]
---

# Infrastructure for [ATT&CK Evaluations](https://evals.mitre.org/) — Qilin & ARMORY CASTLE (2026)

**Note:** During development, the threat actors were referred to by the codenames "Clever Girl" (Qilin) and "Magic Word" (ARMORY CASTLE). These codenames may still appear in internal documentation and configuration files outside of this public release.

Please see [Getting Started](GettingStarted.md) for prerequisites, tooling, and setup guidance for the emulation of Qilin and ARMORY CASTLE.

Intermediate understanding of Terraform, Ansible, AWS, and AWS Billing are considered prerequisites to deploy the infrastructure configuration.

## Providers

!!!
**NOTE**: Access to at least two AWS accounts is required:

1. `aws.default` — an AWS account with cross-account permissions, where on-prem scenarios are emulated.
2. `aws.cloud` — an AWS account with organizations permissions, where cloud-based scenarios are emulated.

Alternatively, you can deploy the infrastructure with existing Detections/Protections accounts:

1. `aws.default` — an AWS account for emulating on-prem scenarios, with cross-account permissions into `aws.cloud-detections` and `aws.cloud-protections`.
2. `aws.cloud-detections`  — an AWS account for emulating cloud-based Detections scenarios.
3. `aws.cloud-protections` — an AWS account for emulating cloud-based Protections scenarios.

Please see the [`orgs`](./terraform/enterpriseround8/orgs/README.md) deployment for approaches to AWS Organizations & Accounts.

!!!

## Infrastructure Overview

The infrastructure below was staged for both Qilin & ARMORY CASTLE (2026).

Initial infrastructure was setup using Terraform, with configurations applied via scripts and configuration files.
Please see the [Deployment Overview](./terraform/README.md) and [Configuration Overview](./ansible/README.md) for technical documentation.

For an overview of traffic redirection used for obfuscation during emulation of Qilin and ARMORY CASTLE adversaries, please see [Traffic Redirection](Traffic-Redirection.md).

-------

- [Infrastructure for ATT\&CK Evaluations — Qilin \& ARMORY CASTLE (2026)](#infrastructure-for-attck-evaluations--qilin--warp-panda-2026)
  - [Scenario Domains & Hosts](#scenario-domains--hosts)
    - [Detections Domain — `islanublar[.]net`](#detections-domain--islanublarnet)
    - [Protections Domain — `islasorna[.]org`](#protections-domain--islasornaorg)
    - [Cloud Environments](#cloud-environments)
    - [Support and Red Team Hosts](#support-and-red-team-hosts)
      - [Validation Hosts](#validation-hosts)
      - [External Benevolent Hosts](#external-benevolent-hosts)
      - [Red Team Hosts](#red-team-hosts)
  - [Network Diagram](#network-diagram)

## Scenario Domains & Hosts

This document provides an overview of the infrastructure support used for the evaluation.
In addition to setup and configuration of virtual machines, this document covers infrastructure support services —
such as domain name services (DNS), mail, and traffic redirection — used to support the evaluation.
Support services are used throughout the evaluation for resource efficiency.

The [Jurassic Park](https://en.wikipedia.org/wiki/Jurassic_Park) franchise inspired the naming scheme for this evaluation's infrastructure.

Enterprise 2026 infrastructure consists of an organization with on-premises resources and an AWS-provided cloud environment,
with network isolation into two environments for Detections and Protections.
Twenty-one (21) hosts are in scope across Detections and Protections.

-------

## Detections Domain — `islanublar[.]net`

The Detections domain `islanublar[.]net` contains eleven (11) virtual machines joined to the `islanublar[.]net` Active Directory domain.

Detections resources are provisioned under [`aws.default`](#providers).

> *DMZ Subnet — 10.22.2.0/24*

| **Hostname** | **OS**              | **IP**        | **Role**                      |
|:-------------|:--------------------|:--------------|:------------------------------|
| `mammoth`    | Windows Server 2025 | `10.22.2.100` | Mail Server                   |
| `giantsloth` | Ubuntu 24.04 LTS    | `10.22.2.101` | Identity Provider (Authentik) |
| `iguanadon`  | Ubuntu 24.04 LTS    | `10.22.2.103` | Guacamole Server              |

<br>

> *Servers Subnet — 10.22.3.0/24*

| **Hostname**  | **OS**                    | **IP**        | **Role**          |
|:--------------|:--------------------------|:--------------|:------------------|
| `triceratops` | Windows Server 2025       | `10.22.3.100` | Domain Controller |
| `stego`       | Windows Server 2025       | `10.22.3.101` | File Server       |
| `brachio`     | Ubuntu 24.04 LTS; ESXi    | `10.22.3.102` | vCenter Server    |

<br>

> *Desktops Subnet — 10.22.4.0/24*

| **Hostname**  | **OS**           | **IP**        | **Role**    |
|:--------------|:-----------------|:--------------|:------------|
| `dimetrodon`  | Windows 11       | `10.22.4.101` | Workstation |
| `pterodactyl` | Windows 11       | `10.22.4.102` | Workstation |
| `megalo`      | Windows 11       | `10.22.4.103` | Workstation |
| `cerato`      | Windows 11       | `10.22.4.104` | Workstation |
| `hippodraco`  | Ubuntu 24.04 LTS | `10.22.4.105` | Workstation |

<br>

-------

## Protections Domain — `islasorna[.]org`

The Protections domain `islasorna[.]org` contains ten (10) virtual machines joined to the `islasorna[.]org` Active Directory domain.

Protections resources are provisioned under [`aws.default`](#providers).

> *DMZ Subnet — 10.23.2.0/24*

| **Hostname** | **OS**              | **IP**        | **Role**                      |
|:-------------|:--------------------|:--------------|:------------------------------|
| `mastodon`   | Windows Server 2025 | `10.23.2.100` | Mail Server                   |
| `sabertooth` | Ubuntu 24.04 LTS    | `10.23.2.101` | Identity Provider (Authentik) |
| `diplo`      | Ubuntu 24.04 LTS    | `10.23.2.103` | Guacamole Server              |

<br>

> *Servers Subnet — 10.23.3.0/24*

| **Hostname**   | **OS**                 | **IP**        | **Role**          |
|:---------------|:-----------------------|:--------------|:------------------|
| `velociraptor` | Windows Server 2025    | `10.23.3.100` | Domain Controller |
| `allo`         | Windows Server 2025    | `10.23.3.101` | File Server       |
| `bronto`       | Ubuntu 24.04 LTS; ESXi | `10.23.3.102` | vCenter Server    |

<br>

> *Desktops Subnet — 10.23.4.0/24*

| **Hostname** | **OS**           | **IP**        | **Role**    |
|:-------------|:-----------------|:--------------|:------------|
| `ankylo`     | Windows 11       | `10.23.4.101` | Workstation |
| `spino`      | Windows 11       | `10.23.4.102` | Workstation |
| `dilopho`    | Windows 11       | `10.23.4.103` | Workstation |
| `gigano`     | Ubuntu 24.04 LTS | `10.23.4.104` | Workstation |

<br>

-------

## Cloud Environments

The Detections and Protections cloud environments do not involve any EC2 hosts.

Cloud resources are provisioned under [`aws.cloud-detections`](#providers) and [`aws.cloud-protections`](#providers).

<br>

-------

## Support and Red Team Hosts

The following hosts are dedicated to networking support and red team use.

### Validation Hosts

The host below is used to perform validation on victim infrastructure in each scenario domain.

| **Hostname** | **OS**     | **IP**        | **Role**                 |
|:-------------|:-----------|:--------------|:-------------------------|
| `preflights` | Kali Linux | `11.11.0.120` | Preflights Validation    |

<br>

### External Benevolent Hosts

The hosts below are not accessible by evaluation participants.

> *Support Subnet — 11.11.0.0/16*

| **Hostname** | **OS**           | **IP**        | **Role**          |
|:-------------|:-----------------|:--------------|:------------------|
| `trilobyte`  | Ubuntu 24.04 LTS | `11.11.0.60`  | DNS Server        |
| `dunkle`     | Ubuntu 24.04 LTS | `11.11.0.92`  | Chocolatey Mirror |
| `ammonite`   | Ubuntu 24.04 LTS | `11.11.0.95`  | Postfix Server    |
| `opabinia`   | Ubuntu 24.04 LTS | `11.11.0.97`  | Apache Web Server |
| `utahraptor` | Ubuntu 24.04 LTS | `11.11.0.98`  | Apache Web Server |

<br>

> *Redirector Subnets*

| **Hostname**  | **OS**           | **Subnet**       | **IP**         | **Role**             |
|:--------------|:-----------------|:-----------------|:---------------|:---------------------|
| `microraptor` | Ubuntu 24.04 LTS | `27.45.0.0/16`   | `27.45.12.9`   | Redirection Server 1 |
| `picoraptor`  | Ubuntu 24.04 LTS | `61.7.0.0/16`    | `61.7.12.8`    | Redirection Server 2 |
| `nanoraptor`  | Ubuntu 24.04 LTS | `86.109.0.0/16`  | `86.109.12.7`  | Redirection Server 3 |
| `milliraptor` | Ubuntu 24.04 LTS | `17.56.0.0/16`   | `17.56.12.6`   | Attacker Proxy       |

*For more about redirection, please see [Traffic Redirection](Traffic-Redirection.md).*

<br>

### Red Team Hosts

The hosts below are not accessible by evaluation participants.

| **Hostname** | **OS**              | **IP**          | **Role**         |
|:-------------|:--------------------|:----------------|:-----------------|
| `trex`       | Kali Linux          | `75.2.0.70`     | Attacker         |
| `jumpbox`    | Windows Server 2025 | `11.11.110.37`  | Windows Jumpbox  |
| `jumpbox2`   | Windows Server 2025 | `17.56.0.38`    | Windows Jumpbox  |

<br>

-------

## Network Diagram

The diagram below shows the layout of all victim hosts, attack platform, and support hosts.
![Evaluations Enterprise 2026](assets/Enterprise-2026-infrastructure-diagram.svg)

## Notice

© 2026 MITRE. Approved for public release. Document number .

Licensed under the Apache License, Version 2.0 (the "License"); you may not use this
file except in compliance with the License. You may obtain a copy of the License at

<http://www.apache.org/licenses/LICENSE-2.0>

Unless required by applicable law or agreed to in writing, software distributed under
the License is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
KIND, either express or implied. See the License for the specific language governing
permissions and limitations under the License.
