# 1. Configure default account AWS Provider
provider "aws" {
  alias                    = "default"
  profile                  = "evals"
  shared_credentials_files = var.aws-shared-credentials
  region                   = var.aws-region
}
