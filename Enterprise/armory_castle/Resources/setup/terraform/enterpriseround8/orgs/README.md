---
tags: [infrastructure, enterprise2026, aws, terraform, organizations, stage1]
label: AWS Account Setup
order: 3
---

# `orgs`

Terraform deployment 1 of 2. Please see the main [Terraform Deployment](../../README.md) page for more information.

Enterprise Evaluation 2026 infrastructure emulates an organization with on-premises resources and an AWS cloud environment.
The `orgs` deployment uses AWS Organizations to create the two accounts for detections and protections.


## Overview

Before proceeding with this stage:
- [ ] Configure the [S3 state backend](../../README.md#state-backends), including an existing bucket and credentials with access to the state. Set the bucket, region, and state key for this stage in `backend.tf`.
- [ ] Ensure you have an existing AWS account for cloud-based resource management (i.e., `aws.cloud`).
- [ ] The `aws.cloud` provider depends on an IAM role called `CrossAccountAccess` under its account, which must have:
  - [ ] `AdministratorAccess` permissions attached
  - [ ] a trust policy allowing `aws.default` (root) to assume this role
- [ ] Please review `orgs/*.tf` for [data sources](https://developer.hashicorp.com/terraform/language/block/data), which may define resources that do not yet exist under your cloud management account.
- [ ] Please review `orgs/deploy.auto.tfvars` to ensure the following variables are set:

| Variable Name                 | Variable Description                                                               |
|-------------------------------|------------------------------------------------------------------------------------|
| `cloud-account-management-id` | 12-digit ID of the parent AWS account where cloud-based scenarios will be emulated |
| `cloud-identity-store-id`     | "d-" prefixed identity store ID of the IAM Identity Center instance                |
| `account-detections-email`    | valid email address used in account creation                                       |
| `account-protections-email`   | valid email address used in account creation                                       |

⭐️ The `aws.cloud` provider points to an existing AWS account in which you have `AdministratorAccess` permissions and API access.

The `aws.cloud` provider creates, manages, and provisions resources to the two accounts,
then publishes account information through this stage's `outputs.tf` for the evaluation environment.
The evaluation environment reads these outputs from S3 using the [`terraform_remote_state`](https://developer.hashicorp.com/terraform/language/state/remote-state-data) data source in `_cloud.tf`. Its bucket, region, and key must match this stage's backend. The following excerpt matches that reader:

```terraform
## enterpriseround8/_cloud.tf

data "terraform_remote_state" "orgs" {
  backend = "s3"
  config = {
    bucket = var.aws-bucket-name
    key    = "${var.vendor}/orgs.tfstate"
    region = var.aws-region
  }
}

locals {
  detections-cloud-account-id  = data.terraform_remote_state.orgs.outputs.account-detections.id
  protections-cloud-account-id = data.terraform_remote_state.orgs.outputs.account-protections.id
}
```

### Import Existing Accounts

If you have two existing AWS accounts to emulate the Detections and Protections scenarios, please include those IDs in `deploy.auto.tfvars`.

It is recommended to place both accounts in the same Organizational Unit (OU). Please ensure the fields marked in `deploy.auto.tfvars` are correctly set to the admin account of this OU. Create a [`CrossAccountAccess` IAM role](../../README.md#cross-account-management) in each account to preserve role-chaining between stages, or change the `role_name` field in `account-detections.tf` and `account-protections.tf` to the name of your cross-account admin role. See documentation on [`role_name`](https://registry.terraform.io/providers/hashicorp/aws/latest/docs/resources/organizations_account.html#role_name-1).
