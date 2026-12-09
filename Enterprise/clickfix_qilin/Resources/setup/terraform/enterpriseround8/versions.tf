terraform {

  required_version = ">=1.1.0"

  required_providers {
    aws = {
      source  = "hashicorp/aws"
      version = "~> 6.45.0"
    }
    ansible = {
      source  = "ansible/ansible"
      version = "~> 1.4.0"
    }
  }
}
