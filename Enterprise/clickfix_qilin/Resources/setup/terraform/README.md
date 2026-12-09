---
tags: [infrastructure, enterprise2026, aws, cloud, terraform, deployment]
label: Deployment Overview
order: 1
icon: "../assets/terraform.svg"
---

# Infrastructure as Code (Terraform)

Enterprise 2026 infrastructure deployment uses two Terraform configurations:

1. [AWS Account Setup: `enterpriseround8/orgs`](./enterpriseround8/orgs/README.md) — creation/setup of Detections & Protections AWS accounts; establishes cross-account access through an assumable role (IAM) in each.
2. [Evaluation Environment: `enterpriseround8`](./enterpriseround8/README.md) — EC2 instances and networking between on-prem, cloud, and any partner infrastructure.  <br>

Both stages store their Terraform state in S3. The evaluation environment reads the account IDs from the account setup stage's S3 state, so deploy `orgs` first.

<!--
`modules` are common components (e.g., `base-vm`, `vpn-client`) or optional features (e.g., `traffic-mirror`), which are referenced by the Terraform configurations above.
-->

> ☀️ After deployment, please see the [Configuration Overview](../ansible/README.md) to configure the infrastructure.

## State Backends

Before running `terraform init`, review the two checked-in backend configurations:

| Stage | Backend configuration |
|-------|-----------------------|
| Account setup | [enterpriseround8/orgs/backend.tf](./enterpriseround8/orgs/backend.tf) |
| Evaluation environment | [enterpriseround8/backend.tf](./enterpriseround8/backend.tf) |

Create or select an existing S3 bucket accessible to your Terraform backend credentials, and set `bucket`, `region`, and `key` in both backend files for your deployment. Keep the two state keys distinct. The backend bucket must exist before initialization; these configurations do not create it. See the [Terraform S3 backend documentation](https://developer.hashicorp.com/terraform/language/backend/s3) for authentication and required permissions. The AWS providers' `profile` and `assume_role` settings do not configure backend authentication.

The account-state reader in [enterpriseround8/_cloud.tf](./enterpriseround8/_cloud.tf) has its own S3 configuration:

| Reader setting | Terraform expression | Required relationship |
|----------------|----------------------|-----------------------|
| Bucket | `var.aws-bucket-name` | Match the account setup backend's bucket. |
| Region | `var.aws-region` | Match the account setup backend's region. |
| Key | `${var.vendor}/orgs.tfstate` | Match the account setup backend's key. |

Set `aws-bucket-name`, `aws-region`, and `vendor` in the evaluation environment's [deploy.auto.tfvars](./enterpriseround8/deploy.auto.tfvars) so this reader matches the account setup backend. It reads the `account-detections` and `account-protections` values declared in [orgs/outputs.tf](./enterpriseround8/orgs/outputs.tf). Keep the account setup stage's [deploy.auto.tfvars](./enterpriseround8/orgs/deploy.auto.tfvars) consistent with your bucket, region, and range name as well. Changing `.tfvars` values does not change the literal bucket, region, or keys in either backend file.

These instructions use Terraform's default workspace. If using another workspace, configure the state reader to select the workspace containing the account setup state as well.


## Terraform Providers

The Terraform/AWS providers distinguish where each resource is deployed. The account setup stage defines `aws.cloud` in [orgs/provider.tf](./enterpriseround8/orgs/provider.tf). The evaluation environment defines `aws.default` in [provider.tf](./enterpriseround8/provider.tf), and `aws.cloud-detections` and `aws.cloud-protections` in [_cloud.tf](./enterpriseround8/_cloud.tf).

1. `aws.default` — this resource is deployed to the default account (on-prem). If none is defined in a resource, assume it is deployed to this account.
2. `aws.cloud` — this resource is deployed to the cloud management account.
   1. `aws.cloud-detections`  — this resource is deployed to the cloud detections account.
   2. `aws.cloud-protections` — this resource is deployed to the cloud protections account.


## Deployment Order

Please review the documentation for both stages before proceeding with the full deployment.
Complete the [state backend configuration](#state-backends) before initializing either stage.
Please note that the `enterpriseround8` deployment references account information from the [outputs](https://developer.hashicorp.com/terraform/language/block/output) in `orgs`.

```bash
## From terraform/, deploy orgs first (aws.cloud)
cd enterpriseround8/orgs/
terraform init
terraform validate
terraform plan --out=tfplan
terraform apply tfplan

## (2) Deploy enterpriseround8 -- ec2, networking, cross-account transit gateway, and other (aws.default, aws.cloud-detections, aws.cloud-protections)
cd ..
bash gen-key.sh
terraform init
terraform validate
terraform plan --out=tfplan
terraform apply tfplan
```

## Cross-Account Management

Role-chaining is essential for staging and deploying resources amongst multiple account providers.
The `aws.cloud`, `aws.cloud-detections`, and `aws.cloud-protections` providers assume IAM roles for cross-account administration. Configure the role names and account references for your own accounts in the provider files linked above. The evaluation environment's `aws.default` provider uses the configured AWS profile directly. The diagram below illustrates the account relationships:

![Cross-Account IAM](../assets/enterprise2025-cross-account-main.jpg)

## Notice

© 2026 MITRE. Approved for public release. Document number .

Licensed under the Apache License, Version 2.0 (the "License"); you may not use this
file except in compliance with the License. You may obtain a copy of the License at

<http://www.apache.org/licenses/LICENSE-2.0>

Unless required by applicable law or agreed to in writing, software distributed under
the License is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
KIND, either express or implied. See the License for the specific language governing
permissions and limitations under the License.
