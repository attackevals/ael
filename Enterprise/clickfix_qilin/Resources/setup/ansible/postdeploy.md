---
tags: [infrastructure, enterprise2026, ansible, setup, postdeploy]
order: -1
---

# Post-Deployment

After configuring the Enterprise 2026 infrastructure, the following manual steps are required.

<!-- TOC -->
* [Post-Deployment](#post-deployment)
  * [Authentik Setup](#authentik-setup)
    * [Procedure](#procedure)
<!-- TOC -->

## Authentik Setup

Authentik requires manual actions to complete setup. The procedure in this section must be done twice, once each for:
1. Detections on `islanublar.net`
2. Protections on `islasorna.org`

### Procedure

Please use the following admin credentials for the Authentik SSO service:

| Authentik SSO URL          | Username | Password                   |
|----------------------------|----------|----------------------------|
| https://sso.islanublar.net | akadmin  | `Drench-Flap-Profile-Vest` |
| https://sso.islasorna.org  | akadmin  | `Drench-Flap-Profile-Vest` |


1. Open a web browser to the Authentik SSO URL, logon with the `akadmin` admin credentials, then select the *Admin interface* (top right corner).
2. Navigate to *Applications > Providers*
![Applications > Providers](../assets/ansible-authentik-gui1.png)

!!!
If *Provider for AWS* is missing, please rerun the `update-authentik-postdeploy.yml`
or the `deploy` Make target that contains this playbook.
!!!

3. Click into *Provider for AWS*
4. Under Metadata, select *Download*
5. Logon to the AWS account of the domain being configured (Detections for Islanublar, Protections for Islasorna)
6. Navigate to *IAM > Access Management > Identity Providers*
7. Select *Add Provider*
8. Name this provider `authentik`
   1. If this is named anything other than `authentik`, this configuration will not work.
9. Under *Metadata document*, select *Choose File*
10. Upload the Metadata file downloaded from the Authentik SSO dashboard (Step 4), then select *Add provider*.
