---
tags: [infrastructure, enterprise2025, aws, ec2, terraform, range, stage2]
label: Evaluation Environment
order: 1
---

# `range`

# ATT&CK Evaluations Enterprise 2026

Terraform deployment 2 of 2. Please see the main [Terraform Deployment](../README.md) page for more information.

Deploy [orgs](./orgs/README.md) first and complete the [S3 state backend configuration](../README.md#state-backends) before running `terraform init`. Configure this stage's bucket, region, and state key in `backend.tf`. Use a different state key from the account setup stage. The separate account-state reader in `_cloud.tf` must point to the account setup stage's S3 state.

Before proceeding with this stage, please review `deploy.auto.tfvars` and ensure these variables are set:

* `cloud-account-management-id` — the 12-digit ID of the cloud management (parent) account, used as the first hop in the role chains in `_cloud.tf`.
* `admin_username` — desired domain admin username to be applied to hosts.
* `admin_password` — desired domain admin password to be applied to hosts.

From `terraform/enterpriseround8/`, run the key-generation script before the Terraform initialization and planning steps:

```bash
bash gen-key.sh
```

The script generates the `aws1` and `aws1-vendor` RSA key pairs in the current directory, matching the paths in `deploy.auto.tfvars`. It skips a key pair when its private-key file already exists and is nonempty.

<!-- BEGIN_TF_DOCS -->
## Requirements

| Name | Version |
| ---- | ------- |
| <a name="requirement_terraform"></a> [terraform](#requirement\_terraform) | >=1.1.0 |
| <a name="requirement_ansible"></a> [ansible](#requirement\_ansible) | ~> 1.4.0 |
| <a name="requirement_aws"></a> [aws](#requirement\_aws) | ~> 6.45.0 |

## Providers

| Name | Version |
| ---- | ------- |
| <a name="provider_ansible"></a> [ansible](#provider\_ansible) | ~> 1.4.0 |
| <a name="provider_aws"></a> [aws](#provider\_aws) | ~> 6.45.0 |
| <a name="provider_aws.cloud-detections"></a> [aws.cloud-detections](#provider\_aws.cloud-detections) | ~> 6.45.0 |
| <a name="provider_aws.cloud-protections"></a> [aws.cloud-protections](#provider\_aws.cloud-protections) | ~> 6.45.0 |
| <a name="provider_aws.default"></a> [aws.default](#provider\_aws.default) | ~> 6.45.0 |
| <a name="provider_terraform"></a> [terraform](#provider\_terraform) | n/a |

## Modules

| Name | Source | Version |
| ---- | ------ | ------- |
| <a name="module_amis"></a> [amis](#module\_amis) | ../modules/aws/amis | n/a |
| <a name="module_choco-srv1"></a> [choco-srv1](#module\_choco-srv1) | ../modules/aws/base-vm | n/a |
| <a name="module_defaults"></a> [defaults](#module\_defaults) | ../modules/aws/defaults | n/a |
| <a name="module_detections-addc-srv1"></a> [detections-addc-srv1](#module\_detections-addc-srv1) | ../modules/aws/base-vm-win | n/a |
| <a name="module_detections-dmz-exchange-srv1"></a> [detections-dmz-exchange-srv1](#module\_detections-dmz-exchange-srv1) | ../modules/aws/base-vm-win | n/a |
| <a name="module_detections-dmz-guac-srv1"></a> [detections-dmz-guac-srv1](#module\_detections-dmz-guac-srv1) | ../modules/aws/base-vm | n/a |
| <a name="module_detections-dmz-sso-srv1"></a> [detections-dmz-sso-srv1](#module\_detections-dmz-sso-srv1) | ../modules/aws/base-vm | n/a |
| <a name="module_detections-file-srv1"></a> [detections-file-srv1](#module\_detections-file-srv1) | ../modules/aws/file-vm-win | n/a |
| <a name="module_detections-ubuntu-desk1"></a> [detections-ubuntu-desk1](#module\_detections-ubuntu-desk1) | ../modules/aws/base-vm | n/a |
| <a name="module_detections-vcenter-srv1"></a> [detections-vcenter-srv1](#module\_detections-vcenter-srv1) | ../modules/aws/base-vm | n/a |
| <a name="module_detections-win11-desk1"></a> [detections-win11-desk1](#module\_detections-win11-desk1) | ../modules/aws/base-vm | n/a |
| <a name="module_detections-win11-desk2"></a> [detections-win11-desk2](#module\_detections-win11-desk2) | ../modules/aws/base-vm | n/a |
| <a name="module_detections-win11-desk3"></a> [detections-win11-desk3](#module\_detections-win11-desk3) | ../modules/aws/base-vm | n/a |
| <a name="module_detections-win11-desk4"></a> [detections-win11-desk4](#module\_detections-win11-desk4) | ../modules/aws/base-vm | n/a |
| <a name="module_dns-srv1"></a> [dns-srv1](#module\_dns-srv1) | ../modules/aws/base-vm | n/a |
| <a name="module_openvpn-client"></a> [openvpn-client](#module\_openvpn-client) | ../modules/aws/vpn-client | n/a |
| <a name="module_postfix-srv1"></a> [postfix-srv1](#module\_postfix-srv1) | ../modules/aws/base-vm | n/a |
| <a name="module_preflights-box1"></a> [preflights-box1](#module\_preflights-box1) | ../modules/aws/base-vm | n/a |
| <a name="module_protections-addc-srv1"></a> [protections-addc-srv1](#module\_protections-addc-srv1) | ../modules/aws/base-vm-win | n/a |
| <a name="module_protections-dmz-exchange-srv1"></a> [protections-dmz-exchange-srv1](#module\_protections-dmz-exchange-srv1) | ../modules/aws/base-vm-win | n/a |
| <a name="module_protections-dmz-guac-srv1"></a> [protections-dmz-guac-srv1](#module\_protections-dmz-guac-srv1) | ../modules/aws/base-vm | n/a |
| <a name="module_protections-dmz-sso-srv1"></a> [protections-dmz-sso-srv1](#module\_protections-dmz-sso-srv1) | ../modules/aws/base-vm | n/a |
| <a name="module_protections-file-srv1"></a> [protections-file-srv1](#module\_protections-file-srv1) | ../modules/aws/file-vm-win | n/a |
| <a name="module_protections-ubuntu-desk1"></a> [protections-ubuntu-desk1](#module\_protections-ubuntu-desk1) | ../modules/aws/base-vm | n/a |
| <a name="module_protections-vcenter-srv1"></a> [protections-vcenter-srv1](#module\_protections-vcenter-srv1) | ../modules/aws/base-vm | n/a |
| <a name="module_protections-win11-desk1"></a> [protections-win11-desk1](#module\_protections-win11-desk1) | ../modules/aws/base-vm | n/a |
| <a name="module_protections-win11-desk2"></a> [protections-win11-desk2](#module\_protections-win11-desk2) | ../modules/aws/base-vm | n/a |
| <a name="module_protections-win11-desk3"></a> [protections-win11-desk3](#module\_protections-win11-desk3) | ../modules/aws/base-vm | n/a |
| <a name="module_red-kali1"></a> [red-kali1](#module\_red-kali1) | ../modules/aws/base-vm | n/a |
| <a name="module_red-win-jumpbox1"></a> [red-win-jumpbox1](#module\_red-win-jumpbox1) | ../modules/aws/base-vm | n/a |
| <a name="module_red-win-jumpbox2"></a> [red-win-jumpbox2](#module\_red-win-jumpbox2) | ../modules/aws/base-vm | n/a |
| <a name="module_redirect-srv1"></a> [redirect-srv1](#module\_redirect-srv1) | ../modules/aws/base-vm | n/a |
| <a name="module_redirect-srv2"></a> [redirect-srv2](#module\_redirect-srv2) | ../modules/aws/base-vm | n/a |
| <a name="module_redirect-srv3"></a> [redirect-srv3](#module\_redirect-srv3) | ../modules/aws/base-vm | n/a |
| <a name="module_redirect-srv4"></a> [redirect-srv4](#module\_redirect-srv4) | ../modules/aws/base-vm | n/a |
| <a name="module_s3"></a> [s3](#module\_s3) | ../modules/aws/s3 | n/a |
| <a name="module_web-srv1"></a> [web-srv1](#module\_web-srv1) | ../modules/aws/base-vm | n/a |
| <a name="module_web-srv2"></a> [web-srv2](#module\_web-srv2) | ../modules/aws/base-vm | n/a |

## Resources

| Name | Type |
| ---- | ---- |
| [ansible_group.domain_detections](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/group) | resource |
| [ansible_group.domain_protections](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/group) | resource |
| [ansible_group.linux](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/group) | resource |
| [ansible_group.linux_cloud](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/group) | resource |
| [ansible_group.linux_kali](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/group) | resource |
| [ansible_group.linux_preflights](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/group) | resource |
| [ansible_group.linux_ubuntu](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/group) | resource |
| [ansible_group.red_jumpbox_servers](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/group) | resource |
| [ansible_group.windows](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/group) | resource |
| [ansible_group.windows_desktops](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/group) | resource |
| [ansible_group.windows_domain_controllers](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/group) | resource |
| [ansible_group.windows_file_servers](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/group) | resource |
| [ansible_group.windows_servers](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/group) | resource |
| [ansible_host.choco-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.detections-addc-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.detections-dmz-exchange-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.detections-dmz-guac-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.detections-dmz-sso-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.detections-file-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.detections-ubuntu-desk1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.detections-vcenter-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.detections-win11-desk1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.detections-win11-desk2](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.detections-win11-desk3](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.detections-win11-desk4](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.dns-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.postfix-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.preflights-box1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.protections-addc-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.protections-dmz-exchange-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.protections-dmz-guac-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.protections-dmz-sso-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.protections-file-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.protections-ubuntu-desk1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.protections-vcenter-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.protections-win11-desk1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.protections-win11-desk2](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.protections-win11-desk3](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.red-kali1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.red-win-jumpbox1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.red-win-jumpbox2](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.redirect-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.redirect-srv2](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.redirect-srv3](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.redirect-srv4](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.web-srv1](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [ansible_host.web-srv2](https://registry.terraform.io/providers/ansible/ansible/latest/docs/resources/host) | resource |
| [aws_dynamodb_table.dynamodb-terraform-state-lock](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/dynamodb_table) | resource |
| [aws_ec2_managed_prefix_list.detections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/ec2_managed_prefix_list) | resource |
| [aws_ec2_managed_prefix_list.neutral](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/ec2_managed_prefix_list) | resource |
| [aws_ec2_managed_prefix_list.neutral_support](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/ec2_managed_prefix_list) | resource |
| [aws_ec2_managed_prefix_list.protections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/ec2_managed_prefix_list) | resource |
| [aws_ec2_managed_prefix_list.vpn](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/ec2_managed_prefix_list) | resource |
| [aws_ec2_transit_gateway.main](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/ec2_transit_gateway) | resource |
| [aws_ec2_transit_gateway_vpc_attachment.detections-tgwa](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/ec2_transit_gateway_vpc_attachment) | resource |
| [aws_ec2_transit_gateway_vpc_attachment.neutral-tgwa](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/ec2_transit_gateway_vpc_attachment) | resource |
| [aws_ec2_transit_gateway_vpc_attachment.protections-tgwa](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/ec2_transit_gateway_vpc_attachment) | resource |
| [aws_eip.detections-nat-eip](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/eip) | resource |
| [aws_eip.neutral-nat-eip](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/eip) | resource |
| [aws_eip.protections-nat-eip](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/eip) | resource |
| [aws_iam_policy.admin_policy-detections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_policy) | resource |
| [aws_iam_policy.admin_policy-protections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_policy) | resource |
| [aws_iam_policy_attachment.detections_admin_policy_sso](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_policy_attachment) | resource |
| [aws_iam_policy_attachment.detections_vendor_policy_sso](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_policy_attachment) | resource |
| [aws_iam_policy_attachment.protections_admin_policy_sso](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_policy_attachment) | resource |
| [aws_iam_policy_attachment.protections_vendor_policy_sso](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_policy_attachment) | resource |
| [aws_iam_role.cloudwatch-detections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role) | resource |
| [aws_iam_role.cloudwatch-protections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role) | resource |
| [aws_iam_role.detections_authentik_admin_role](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role) | resource |
| [aws_iam_role.detections_authentik_vendor_role](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role) | resource |
| [aws_iam_role.detections_cross_account_role](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role) | resource |
| [aws_iam_role.protections_authentik_admin_role](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role) | resource |
| [aws_iam_role.protections_authentik_vendor_role](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role) | resource |
| [aws_iam_role.protections_cross_account_role](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role) | resource |
| [aws_iam_role_policy.detections_snapshot_management](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role_policy) | resource |
| [aws_iam_role_policy.protections_snapshot_management](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role_policy) | resource |
| [aws_iam_role_policy_attachment.ssmic-detections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role_policy_attachment) | resource |
| [aws_iam_role_policy_attachment.ssmic-protections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role_policy_attachment) | resource |
| [aws_iam_role_policy_attachment.ssmpatch-detections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role_policy_attachment) | resource |
| [aws_iam_role_policy_attachment.ssmpatch-protections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role_policy_attachment) | resource |
| [aws_iam_role_policy_attachment.ssmserver-detections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role_policy_attachment) | resource |
| [aws_iam_role_policy_attachment.ssmserver-protections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/iam_role_policy_attachment) | resource |
| [aws_internet_gateway.detections-igw](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/internet_gateway) | resource |
| [aws_internet_gateway.neutral-igw](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/internet_gateway) | resource |
| [aws_internet_gateway.protections-igw](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/internet_gateway) | resource |
| [aws_key_pair.ssh-key-pair](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/key_pair) | resource |
| [aws_key_pair.ssh-key-pair-vendor](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/key_pair) | resource |
| [aws_nat_gateway.detections-nat](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/nat_gateway) | resource |
| [aws_nat_gateway.neutral-nat](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/nat_gateway) | resource |
| [aws_nat_gateway.protections-nat](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/nat_gateway) | resource |
| [aws_network_interface.redirect1-b](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/network_interface) | resource |
| [aws_network_interface.redirect2-b](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/network_interface) | resource |
| [aws_network_interface.redirect3-b](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/network_interface) | resource |
| [aws_network_interface.redirect4-b](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/network_interface) | resource |
| [aws_route_table.detections-rtb](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table) | resource |
| [aws_route_table.detections-rtb-public](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table) | resource |
| [aws_route_table.neutral-rtb](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table) | resource |
| [aws_route_table.neutral-rtb-public](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table) | resource |
| [aws_route_table.neutral-support-rtb](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table) | resource |
| [aws_route_table.protections-rtb](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table) | resource |
| [aws_route_table.protections-rtb-public](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table) | resource |
| [aws_route_table_association.detections-desk-rtba](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.detections-dmz-rtba](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.detections-nat-rtba](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.detections-srv-rtba](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.detections-tgw-rtba](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.detections-vpn-rtba](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.neutral](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.neutral-nat](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.neutral-redirect1](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.neutral-redirect2](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.neutral-redirect3](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.neutral-redirect4](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.neutral-support](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.neutral-tgw](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.protections-desk-rtba](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.protections-dmz-rtba](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.protections-nat-rtba](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.protections-srv-rtba](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_route_table_association.protections-tgw-rtba](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/route_table_association) | resource |
| [aws_s3_object.enterpriseround8](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/s3_object) | resource |
| [aws_security_group.allow-outbound-detections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group) | resource |
| [aws_security_group.allow-outbound-neutral](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group) | resource |
| [aws_security_group.allow-outbound-protections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group) | resource |
| [aws_security_group.block-outbound-detections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group) | resource |
| [aws_security_group.block-outbound-neutral](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group) | resource |
| [aws_security_group.block-outbound-protections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group) | resource |
| [aws_security_group.detections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group) | resource |
| [aws_security_group.detections-dmz](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group) | resource |
| [aws_security_group.neutral](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group) | resource |
| [aws_security_group.protections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group) | resource |
| [aws_security_group.protections-dmz](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group) | resource |
| [aws_security_group_rule.outbound-allow-detections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group_rule) | resource |
| [aws_security_group_rule.outbound-allow-neutral](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group_rule) | resource |
| [aws_security_group_rule.outbound-allow-protections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group_rule) | resource |
| [aws_security_group_rule.outbound-lockdown-detections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group_rule) | resource |
| [aws_security_group_rule.outbound-lockdown-neutral](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group_rule) | resource |
| [aws_security_group_rule.outbound-lockdown-protections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/security_group_rule) | resource |
| [aws_subnet.detections-desktops](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.detections-dmz](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.detections-nat](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.detections-servers](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.detections-tgw](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.neutral](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.neutral-nat](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.neutral-redirect1](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.neutral-redirect2](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.neutral-redirect3](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.neutral-redirect4](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.neutral-support](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.neutral-tgw](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.protections-desktops](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.protections-dmz](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.protections-nat](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.protections-servers](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.protections-tgw](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_subnet.vpn](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/subnet) | resource |
| [aws_vpc.detections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc) | resource |
| [aws_vpc.neutral](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc) | resource |
| [aws_vpc.protections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc) | resource |
| [aws_vpc_dhcp_options.dns_resolver](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_dhcp_options) | resource |
| [aws_vpc_dhcp_options_association.dns_resolver_detections](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_dhcp_options_association) | resource |
| [aws_vpc_dhcp_options_association.dns_resolver_neutral](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_dhcp_options_association) | resource |
| [aws_vpc_ipv4_cidr_block_association.nat-cidr](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_ipv4_cidr_block_association) | resource |
| [aws_vpc_ipv4_cidr_block_association.neutral_cidrs](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_ipv4_cidr_block_association) | resource |
| [aws_vpc_ipv4_cidr_block_association.protections-nat-cidr](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_ipv4_cidr_block_association) | resource |
| [aws_vpc_ipv4_cidr_block_association.protections-tgw-cidr](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_ipv4_cidr_block_association) | resource |
| [aws_vpc_ipv4_cidr_block_association.tgw-cidr](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_ipv4_cidr_block_association) | resource |
| [aws_vpc_ipv4_cidr_block_association.vpn-cidr](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_ipv4_cidr_block_association) | resource |
| [aws_vpc_security_group_egress_rule.detections_allow_all_outbound](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_security_group_egress_rule) | resource |
| [aws_vpc_security_group_egress_rule.neutral_egress](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_security_group_egress_rule) | resource |
| [aws_vpc_security_group_egress_rule.protections_allow_all_outbound](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_security_group_egress_rule) | resource |
| [aws_vpc_security_group_ingress_rule.detections_dmz_ingress](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_security_group_ingress_rule) | resource |
| [aws_vpc_security_group_ingress_rule.detections_prefix_list_ingress](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_security_group_ingress_rule) | resource |
| [aws_vpc_security_group_ingress_rule.detections_self_ingress](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_security_group_ingress_rule) | resource |
| [aws_vpc_security_group_ingress_rule.main](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_security_group_ingress_rule) | resource |
| [aws_vpc_security_group_ingress_rule.neutral_allowed_self_ingress](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_security_group_ingress_rule) | resource |
| [aws_vpc_security_group_ingress_rule.neutral_prefix_list_ingress](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_security_group_ingress_rule) | resource |
| [aws_vpc_security_group_ingress_rule.protections_dmz_ingress](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_security_group_ingress_rule) | resource |
| [aws_vpc_security_group_ingress_rule.protections_prefix_list_ingress](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_security_group_ingress_rule) | resource |
| [aws_vpc_security_group_ingress_rule.protections_self_ingress](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/vpc_security_group_ingress_rule) | resource |
| [aws_caller_identity.default](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/data-sources/caller_identity) | data source |
| [aws_ec2_managed_prefix_list.outbound](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/data-sources/ec2_managed_prefix_list) | data source |
| [aws_iam_policy_document.detections_snapshot_management](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/data-sources/iam_policy_document) | data source |
| [aws_iam_policy_document.protections_snapshot_management](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/data-sources/iam_policy_document) | data source |
| [aws_instance.range](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/data-sources/instance) | data source |
| [aws_instances.range](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/data-sources/instances) | data source |
| [aws_s3_bucket.vendors](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/data-sources/s3_bucket) | data source |
| [terraform_remote_state.orgs](https://registry.terraform.io/providers/hashicorp/terraform/latest/docs/data-sources/remote_state) | data source |

## Inputs

| Name | Description | Type | Default | Required |
| ---- | ----------- | ---- | ------- | :------: |
| <a name="input_admin_password"></a> [admin\_password](#input\_admin\_password) | Default password for Windows Server administrators | `string` | n/a | yes |
| <a name="input_admin_username"></a> [admin\_username](#input\_admin\_username) | Default username for Windows Server administrators | `string` | n/a | yes |
| <a name="input_aws-bucket-name"></a> [aws-bucket-name](#input\_aws-bucket-name) | Name of S3 bucket for managing Terraform state across vendor ranges | `string` | n/a | yes |
| <a name="input_aws-region"></a> [aws-region](#input\_aws-region) | AWS region to use, (default: us-east-1) | `string` | `"us-east-1"` | no |
| <a name="input_aws-region-az"></a> [aws-region-az](#input\_aws-region-az) | AWS availability zone to use, (default: us-east-1a) | `string` | `"us-east-1a"` | no |
| <a name="input_aws-shared-credentials"></a> [aws-shared-credentials](#input\_aws-shared-credentials) | AWS credentials to use with Terraform | `list(string)` | <pre>[<br/>  "~/.aws/credentials"<br/>]</pre> | no |
| <a name="input_category"></a> [category](#input\_category) | Category of resource group (used for ansible automation) | `string` | n/a | yes |
| <a name="input_charge-code"></a> [charge-code](#input\_charge-code) | Charge code for current evaluation | `string` | n/a | yes |
| <a name="input_cloud-account-management-id"></a> [cloud-account-management-id](#input\_cloud-account-management-id) | 12-digit AWS Account ID for the cloud management (parent) account | `string` | n/a | yes |
| <a name="input_cross-account-role-name"></a> [cross-account-role-name](#input\_cross-account-role-name) | IAM Role name to enable cross-account management of resources in the Detections or Protections accounts | `string` | `"CrossAccountSnapshotRole"` | no |
| <a name="input_domain_name_detections"></a> [domain\_name\_detections](#input\_domain\_name\_detections) | Domain name for detections | `string` | n/a | yes |
| <a name="input_domain_name_protections"></a> [domain\_name\_protections](#input\_domain\_name\_protections) | Domain name for protections | `string` | n/a | yes |
| <a name="input_domain_tld_detections"></a> [domain\_tld\_detections](#input\_domain\_tld\_detections) | Domain tld for detections | `string` | n/a | yes |
| <a name="input_domain_tld_protections"></a> [domain\_tld\_protections](#input\_domain\_tld\_protections) | Domain tld for protections | `string` | n/a | yes |
| <a name="input_environment"></a> [environment](#input\_environment) | (Optional) Environment tag of resource group | `string` | `"Development"` | no |
| <a name="input_shutdown_ok"></a> [shutdown\_ok](#input\_shutdown\_ok) | Whether the resource can be safely disabled or shutdown | `string` | `"vendor-schedule"` | no |
| <a name="input_ssh_private_key_path"></a> [ssh\_private\_key\_path](#input\_ssh\_private\_key\_path) | Path to SSH private key to use for Linux ssh systems (public and private key must be matching pair) | `string` | n/a | yes |
| <a name="input_ssh_private_key_path_vendor"></a> [ssh\_private\_key\_path\_vendor](#input\_ssh\_private\_key\_path\_vendor) | Path to SSH private key to use for preflights Linux box (public and private key must be matching pair) | `string` | n/a | yes |
| <a name="input_ssh_public_key_path"></a> [ssh\_public\_key\_path](#input\_ssh\_public\_key\_path) | Path to SSH public key to use for Linux ssh systems (public and private key must be matching pair) | `string` | n/a | yes |
| <a name="input_ssh_public_key_path_vendor"></a> [ssh\_public\_key\_path\_vendor](#input\_ssh\_public\_key\_path\_vendor) | Path to SSH public key to use for preflights Linux box (public and private key must be matching pair) | `string` | n/a | yes |
| <a name="input_vendor"></a> [vendor](#input\_vendor) | Name of vendor to associate to range | `string` | n/a | yes |

## Outputs

| Name | Description |
| ---- | ----------- |
| <a name="output_cacert"></a> [cacert](#output\_cacert) | output cert and key separately to simplify redirecting to file used to generate vpn profiles |
| <a name="output_cakey"></a> [cakey](#output\_cakey) | n/a |
| <a name="output_clevergirl-red-infrastructure-json"></a> [clevergirl-red-infrastructure-json](#output\_clevergirl-red-infrastructure-json) | n/a |
| <a name="output_debug_instance"></a> [debug\_instance](#output\_debug\_instance) | n/a |
| <a name="output_debug_instances"></a> [debug\_instances](#output\_debug\_instances) | n/a |
| <a name="output_default_tags"></a> [default\_tags](#output\_default\_tags) | n/a |
| <a name="output_detections_role_arn"></a> [detections\_role\_arn](#output\_detections\_role\_arn) | ARN of the Detections cross-account snapshot role |
| <a name="output_endpointid"></a> [endpointid](#output\_endpointid) | n/a |
| <a name="output_magicword-red-infrastructure-json"></a> [magicword-red-infrastructure-json](#output\_magicword-red-infrastructure-json) | n/a |
| <a name="output_range_hosts"></a> [range\_hosts](#output\_range\_hosts) | Hostnames + IPs |
| <a name="output_range_machines"></a> [range\_machines](#output\_range\_machines) | Machine names |
| <a name="output_rdp_data"></a> [rdp\_data](#output\_rdp\_data) | RDP output must be list of lists like [ [name, ip], ... ] for rdp profile generation |
| <a name="output_settings"></a> [settings](#output\_settings) | n/a |
| <a name="output_vendor_uuid"></a> [vendor\_uuid](#output\_vendor\_uuid) | # needed for ansible inv. |
| <a name="output_vpn"></a> [vpn](#output\_vpn) | n/a |
| <a name="output_vpn-assoc"></a> [vpn-assoc](#output\_vpn-assoc) | if output, terraform will include this in destroy plan |
| <a name="output_vpn_connections_info"></a> [vpn\_connections\_info](#output\_vpn\_connections\_info) | n/a |
<!-- END_TF_DOCS -->
