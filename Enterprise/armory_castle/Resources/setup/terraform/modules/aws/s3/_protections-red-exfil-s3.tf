########################################
# red  S3 access group and policies (garnet)
########################################
resource "aws_s3_bucket" "per-range-s3-garnet" {
  provider = aws.default
  bucket   = "${var.name-prefix}-garnet"

  tags = merge(var.tags, { Name = "${var.name-prefix}-garnet-s3" })
}

resource "aws_iam_user" "red-exfil-s3-user-garnet" {
  provider = aws.default
  name     = "${var.name-prefix}-garnet-user"
  tags     = merge(var.tags, { Name = "${var.name-prefix}-garnet-user" })
}

resource "aws_iam_group_membership" "per-range-s3-garnet" {
  provider = aws.default
  name     = "${var.name-prefix}-garnet-group"

  users = [
    aws_iam_user.red-exfil-s3-user-garnet.name,
  ]

  group = aws_iam_group.red-exfil-s3-garnet.name
}

###################################
# red  S3 access group and policies
###################################
resource "aws_iam_group" "red-exfil-s3-garnet" {
  provider = aws.default
  name     = "${var.name-prefix}-garnet"
}

resource "aws_iam_policy" "red-exfil-s3-policy-garnet" {
  provider    = aws.default
  name        = "${var.name-prefix}-garnet-policy"
  path        = "/"
  description = "${var.name-prefix} Garnet Policy"

  policy = jsonencode({
    "Version" : "2012-10-17",
    "Statement" : [
      {
        "Sid" : "ListObjectsInBucket",
        "Effect" : "Allow",
        "Action" : ["s3:ListBucket"],
        "Resource" : ["arn:aws:s3:::${aws_s3_bucket.per-range-s3-garnet.bucket}"]
      },
      {
        "Sid" : "AllObjectActions",
        "Effect" : "Allow",
        "Action" : "s3:*Object",
        "Resource" : ["arn:aws:s3:::${aws_s3_bucket.per-range-s3-garnet.bucket}/*"]
      }
    ]
  })
  tags = merge(var.tags, { Name = "${var.name-prefix}-garnet-policy" })
}

resource "aws_iam_group_policy_attachment" "red-exfil-s3_policy_garnet" {
  provider   = aws.default
  group      = aws_iam_group.red-exfil-s3-garnet.name
  policy_arn = aws_iam_policy.red-exfil-s3-policy-garnet.arn
}
