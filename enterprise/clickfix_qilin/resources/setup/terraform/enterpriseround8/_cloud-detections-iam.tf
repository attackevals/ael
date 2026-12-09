###########################
# Shared IAM Policy Document
###########################
locals {
  detections-sso-admin-role  = "${lower(var.domain_name_detections)}-sso-admin"
  detections-sso-vendor-role = "${lower(var.domain_name_detections)}-sso-vendor"

  admin_policy_document = {
    Version = "2012-10-17"
    Statement = [
      {
        Sid = "VisualEditor0",
        NotAction = [
          "organizations:*",
          "account:*"
        ]
        Effect   = "Allow"
        Resource = "*"
      },
      {
        Sid    = "VisualEditor2",
        Effect = "Allow"
        Action = [
          "account:GetAccountInformation",
          "account:GetPrimaryEmail",
          "account:ListRegions",
          "ec2-instance-connect:SendSerialConsoleSSHPublicKey"
        ],
        Resource = "*"
      },
      {
        Sid    = "VisualEditor1",
        Effect = "Allow"
        Action = [
          "account:GetAccountInformation",
          "account:GetPrimaryEmail",
          "account:ListRegions",
          "ec2-instance-connect:SendSerialConsoleSSHPublicKey",
          "iam:ListMFADevices",
          "iam:GetUser",
          "iam:ListSigningCertificates",
          "iam:GetLoginProfile",
          "iam:ChangePassword",
          "iam:ListAccessKeys"
        ],
        Resource = "arn:aws:iam::*:user/$${aws:username}"
      },
    ]
  }
}

###########################
# Cloudwatch Role
###########################
resource "aws_iam_role" "cloudwatch-detections" {
  provider = aws.cloud-detections

  name = "CloudWatchAgentServerRole"

  assume_role_policy = <<EOF
{
  "Version": "2012-10-17",
  "Statement": [
    {
      "Effect": "Allow",
      "Principal": {
        "Service": "ec2.amazonaws.com"
      },
      "Action": "sts:AssumeRole"
    }
  ]
}
EOF
}

resource "aws_iam_role_policy_attachment" "ssmic-detections" {
  provider   = aws.cloud-detections
  role       = aws_iam_role.cloudwatch-detections.name
  policy_arn = "arn:aws:iam::aws:policy/AmazonSSMManagedInstanceCore"
}
resource "aws_iam_role_policy_attachment" "ssmpatch-detections" {
  provider   = aws.cloud-detections
  role       = aws_iam_role.cloudwatch-detections.name
  policy_arn = "arn:aws:iam::aws:policy/AmazonSSMPatchAssociation"
}
resource "aws_iam_role_policy_attachment" "ssmserver-detections" {
  provider   = aws.cloud-detections
  role       = aws_iam_role.cloudwatch-detections.name
  policy_arn = "arn:aws:iam::aws:policy/CloudWatchAgentServerPolicy"
}

###########################
# Admin group and policies
###########################

resource "aws_iam_policy" "admin_policy-detections" {
  provider    = aws.cloud-detections
  name        = "admin_policy"
  path        = "/"
  description = "Admin Access Policy"

  policy = jsonencode(local.admin_policy_document)
}


# IAM Role
resource "aws_iam_role" "detections_cross_account_role" {
  provider = aws.cloud-detections

  name        = var.cross-account-role-name
  description = "Role for cross-account snapshot management"

  # Assume Role Policy
  assume_role_policy = jsonencode({
    Version = "2012-10-17"
    Statement = [
      {
        Sid    = "AllowTrustedAccountRoot"
        Effect = "Allow"
        Principal = {
          AWS = "arn:aws:iam::${data.aws_caller_identity.default.account_id}:root"
        }
        Action = "sts:AssumeRole"
      },
      {
        Sid    = "AllowLambdaSnapshotRole"
        Effect = "Allow"
        Principal = {
          AWS = [
            "arn:aws:iam::${data.aws_caller_identity.default.account_id}:role/AWSLambdaSnapshotCreationJobRole",
            "arn:aws:iam::${data.aws_caller_identity.default.account_id}:role/service-role/ManageRangeState-role-2r6n9l3v",
            "arn:aws:iam::${data.aws_caller_identity.default.account_id}:role/service-role/ManageRangeShutdownSchedule-role-denphdj5"
          ]
        }
        Action = "sts:AssumeRole"
      }
    ]
  })

  # Merge common tags with role-specific tags
  tags = merge(
    local.detections-cloud-tags, {
      Name        = var.cross-account-role-name
      Service     = "Snapshot Management"
      Description = "Cross-account access role for snapshot management"
    }
  )
}

# Policy document for snapshot management
data "aws_iam_policy_document" "detections_snapshot_management" {
  provider = aws.cloud-detections

  statement {
    sid    = "AllowSnapshotCreation"
    effect = "Allow"
    actions = [
      "ec2:CreateSnapshot",
      "ec2:CreateSnapshots",
      "ec2:DeleteSnapshot",
      "ec2:DescribeSnapshots",
      "ec2:ModifySnapshotAttribute",
      "ec2:ResetSnapshotAttribute"
    ]
    resources = ["*"]
  }

  statement {
    sid    = "AllowVolumeAndInstanceAccess"
    effect = "Allow"
    actions = [
      "ec2:DescribeVolumes",
      "ec2:DescribeInstances",
      "ec2:RebootInstances",
      "ec2:StartInstances",
      "ec2:StopInstances"
    ]
    resources = ["*"]
  }

  statement {
    sid    = "AllowTagging"
    effect = "Allow"
    actions = [
      "ec2:CreateTags",
      "ec2:DeleteTags"
    ]
    resources = [
      "arn:aws:ec2:*::snapshot/*",
      "arn:aws:ec2:*:${local.detections-cloud-account-id}:instance/*"
    ]
  }
}

# Inline policy attachment to the role
resource "aws_iam_role_policy" "detections_snapshot_management" {
  provider = aws.cloud-detections
  name     = "snapshot-management-policy"
  role     = aws_iam_role.detections_cross_account_role.id
  policy   = data.aws_iam_policy_document.detections_snapshot_management.json
}

##########################################
# Assumable Roles for Authentik (scenario)
##########################################

resource "aws_iam_role" "detections_authentik_admin_role" {
  provider = aws.cloud-detections

  name        = local.detections-sso-admin-role
  description = "Role for SSO admin"

  # Assume Role Policy
  assume_role_policy = jsonencode({
    Version : "2012-10-17"
    Statement : [
      {
        Effect : "Allow",
        Principal : {
          Federated : "arn:aws:iam::${local.detections-cloud-account-id}:saml-provider/authentik"
        }
        Action : "sts:AssumeRoleWithSAML"
        Condition : {
          StringEquals : {
            "SAML:aud" : "https://signin.aws.amazon.com/saml"
          }
        }
      }
    ]
  })

  # Merge common tags with role-specific tags
  tags = merge(
    local.detections-cloud-tags, {
      Service = "Authentik SSO"
    }
  )
}

resource "aws_iam_policy_attachment" "detections_admin_policy_sso" {
  provider   = aws.cloud-detections
  name       = "admin-sso-attachment"
  roles      = [aws_iam_role.detections_authentik_admin_role.name]
  policy_arn = aws_iam_policy.admin_policy-detections.arn
}

##########################################
# Assumable Roles for Authentik (vendor)
##########################################
resource "aws_iam_role" "detections_authentik_vendor_role" {
  provider = aws.cloud-detections

  name        = local.detections-sso-vendor-role
  description = "Role for SSO vendor"

  # Assume Role Policy
  assume_role_policy = jsonencode({
    Version : "2012-10-17"
    Statement : [
      {
        Effect : "Allow",
        Principal : {
          Federated : "arn:aws:iam::${local.detections-cloud-account-id}:saml-provider/authentik"
        }
        Action : "sts:AssumeRoleWithSAML"
        Condition : {
          StringEquals : {
            "SAML:aud" : "https://signin.aws.amazon.com/saml"
          }
        }
      }
    ]
  })

  # Merge common tags with role-specific tags
  tags = merge(
    local.detections-cloud-tags, {
      Service = "Authentik SSO"
    }
  )
}

resource "aws_iam_policy_attachment" "detections_vendor_policy_sso" {
  provider   = aws.cloud-detections
  name       = "vendor-sso-attachment"
  roles      = [aws_iam_role.detections_authentik_vendor_role.name]
  policy_arn = "arn:aws:iam::aws:policy/ReadOnlyAccess"
}
