---
tags: [infrastructure, enterprise2026, networking, redirectors, traffic]
---

# Traffic Redirection

- [Traffic Redirection](#traffic-redirection)
  - [Overview](#overview)
  - [Table of URLs and IPs used by Redirectors](#table-of-urls-and-ips-used-by-redirectors)
  - [Attacker Proxy — `milliraptor`](#attacker-proxy--milliraptor)

## Overview

Three redirectors (`microraptor`, `picoraptor`, and `nanoraptor`) are used to distribute the traffic across subnets and IP address ranges. A fourth host, `milliraptor`, serves as an attacker proxy (see [Attacker Proxy](#attacker-proxy--milliraptor)).

Traffic redirection is performed using [iptables](https://www.netfilter.org/) NAT masquerading, with traffic sent to specific destination IP address and port combinations being redirected to a specific IP address and port. Scripts in the `ansible/playbooks/files/redirectors` folder provide the following functionality:

1. `enable-traffic-forwarding-rules-redirect.sh.j2`
   - A template script that is populated and run to configure multiple network forwarding rules on a server.
2. `disable-traffic-forwarding-rules.sh`
   - Running the script on a server will disable and clear any network forwarding rules in place.
3. `print-traffic-forwarding-rules.sh`
   - Running the script will print to standard output the network forwarding rules currently configured.

<br>

## Table of URLs and IPs used by Redirectors

| **Scenario Purpose**                                             | **Redirection Domain**                           | **Redirection Source IP** | **Redirector** | **Redirection Source Port(s)** | **Destination Host** | **Destination Port(s)** |
|:-----------------------------------------------------------------|:-------------------------------------------------|:--------------------------|:---------------|:-------------------------------|:---------------------|:------------------------|
| <nobr> Qilin: Hosting ClickFix Scripts </nobr>                   | <nobr> `newdinocryolaboratories.com` </nobr>     | 27.45.232.55              | `microraptor`  | 80                             | `trex`               | 8001                    |
| <nobr> Qilin: File Server (Lumma Loader) </nobr>                 | <nobr> `ingensolutionscorp.com` </nobr>          | 27.45.15.38               | `microraptor`  | 443                            | `trex`               | 8002                    |
| <nobr> Qilin: Lumma C2 </nobr>                                   | <nobr> `dennishastheembryos.com` </nobr>         | 27.45.99.108              | `microraptor`  | 443                            | `trex`               | 8003                    |
| <nobr> Qilin: rclone Listener </nobr>                            | <nobr> `muldoonclevergirl.net` </nobr>           | 61.7.232.54               | `picoraptor`   | 443                            | `trex`               | 8004                    |
| <nobr> ARMORY CASTLE: BRICKSTEAL Credential/NTDS Exfil </nobr>   | <nobr> `trexishungryforinfo.com` </nobr>         | 86.109.232.53             | `nanoraptor`   | 443                            | `trex`               | 8005                    |
| <nobr> ARMORY CASTLE: BRICKSTORM C2 </nobr>                      | <nobr> `youdidntsaythemagicword.net` </nobr>     | 86.109.15.36              | `nanoraptor`   | 443                            | `trex`               | 8005                    |
| <nobr> ARMORY CASTLE: Adversary Reverse Shell </nobr>            | <nobr> `wat3rfalls.org` </nobr>                  | 86.109.54.131             | `nanoraptor`   | 8000                           | `trex`               | 8000                    |
| <nobr> Preflights </nobr>                                        | <nobr> `evals-preflights.org` </nobr>            | 27.45.158.146             | `microraptor`  | 443                            | `trex`               | 8002                    |
| <nobr> Staged Email: Postfix Relay </nobr>                       | <nobr> `jurassicparkmailroom.com` </nobr>        | 61.7.158.145              | `picoraptor`   | 2525                           | `ammonite`           | 2525                    |
| <nobr> Protections Test 1: Hosting ClickFix Resources </nobr>    | <nobr> `drgrantdigsitefindings.com` </nobr>      | 61.7.15.37                | `picoraptor`   | 80<br>443                      | `trex`               | 8001<br>8002            |
| <nobr> Protections Test 1: MeshCentral RMM Server </nobr>        | <nobr> `drhenrywubioengineeringblog.net` </nobr> | 61.7.99.107               | `picoraptor`   | 443                            | `trex`               | 8007                    |
| <nobr> Protections Test 1: File Server </nobr>                   | <nobr> `themurphykidsbaseball.net` </nobr>       | 61.7.54.132               | `picoraptor`   | 443                            | `trex`               | 8002                    |
| <nobr> Protections Test 2: Lumma C2 </nobr>                      | <nobr> `nedrysprogrammerguide.com` </nobr>       | 27.45.54.133              | `microraptor`  | 443                            | `trex`               | 8003                    |
| <nobr> Protections Test 4: BRICKSTORM C2 </nobr>                 | <nobr> `johnhammondmemoirs.net` </nobr>          | 86.109.99.106             | `nanoraptor`   | 443                            | `trex`               | 8005                    |

<br>

## Attacker Proxy — `milliraptor`

`milliraptor` (Redirection Server 4) acts as an attacker-side proxy, not a domain redirector. Red-team traffic from `trex` goes through it, so actions against the victim range appear to come from `milliraptor`'s external IP addresses instead of the attack platform. Adversaries do this to mask their own infrastructure and underlying IP addresses (T1090.002 Proxy: External Proxy).

| **Profile**                           | **Source IP**   |
|:--------------------------------------|:----------------|
| Qilin (Detections Scenario 1)         | `17.56.12.6`    |
| ARMORY CASTLE (Detections Scenario 2) | `17.56.232.52`  |
| Protections Test 2                    | `17.56.15.35`   |
| Protections Test 3                    | `17.56.99.105`  |
| Protections Test 4                    | `17.56.54.130`  |
| Protections Test 5                    | `17.56.158.143` |

Configuration: `ansible/playbooks/scenario/configure-redirect4-danted.yml`
