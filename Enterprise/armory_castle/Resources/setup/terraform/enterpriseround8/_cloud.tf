locals {
  ### disable if defined in _transit-gateway-cloud.tf
  cloud_option_prefix_lists = {}
  cloud_option_cidrs        = {}
}

# cd orgs
# tfpp & tfap

# Create accounts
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

# Configure secondary providers
provider "aws" {
  alias                    = "cloud-detections"
  profile                  = "evals"
  region                   = var.aws-region
  shared_credentials_files = var.aws-shared-credentials
  assume_role {
    role_arn     = "arn:aws:iam::${var.cloud-account-management-id}:role/CrossAccountAccess"
    session_name = "terraform-${var.vendor}-detections-mgmt"
  }
  assume_role {
    role_arn     = "arn:aws:iam::${local.detections-cloud-account-id}:role/CrossAccountAccess"
    session_name = "terraform-${var.vendor}-detections"
  }
}

provider "aws" {
  alias                    = "cloud-protections"
  profile                  = "evals"
  region                   = var.aws-region
  shared_credentials_files = var.aws-shared-credentials
  assume_role {
    role_arn     = "arn:aws:iam::${var.cloud-account-management-id}:role/CrossAccountAccess"
    session_name = "terraform-${var.vendor}-protections-mgmt"
  }
  assume_role {
    role_arn     = "arn:aws:iam::${local.protections-cloud-account-id}:role/CrossAccountAccess"
    session_name = "terraform-${var.vendor}-protections"
  }
}


module "s3" {
  providers = {
    aws.default           = aws.default
    aws.cloud-detections  = aws.cloud-detections
    aws.cloud-protections = aws.cloud-protections
  }
  source                       = "../modules/aws/s3"
  aws-shared-credentials       = var.aws-shared-credentials
  cloud-account-management-id  = var.cloud-account-management-id    # aws.cloud
  cloud-account-detections-id  = local.detections-cloud-account-id  # aws.cloud-detections
  cloud-account-protections-id = local.protections-cloud-account-id # aws.cloud-protections
  name-prefix                  = local.name-prefix
  vendor                       = var.vendor
  tags                         = module.defaults.tags
}
