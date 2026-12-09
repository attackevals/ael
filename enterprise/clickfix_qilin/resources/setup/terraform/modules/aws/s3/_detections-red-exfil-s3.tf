########################################
# red  S3 access group and policies
########################################
resource "aws_s3_bucket" "per-range-s3-vermillion" {
  provider = aws.default
  bucket   = "${var.name-prefix}-vermillion"

  tags = merge(local.attacker-tags, { Name = "${var.name-prefix}-vermillion-s3" })
}

resource "aws_iam_user" "red-exfil-s3-user-vermillion" {
  provider = aws.default
  name     = "${var.name-prefix}-vermillion-user"
  tags     = merge(var.tags, { Name = "${var.name-prefix}-vermillion-user" })
}

resource "aws_iam_group_membership" "per-range-s3-vermillion" {
  provider = aws.default
  name     = "${var.name-prefix}-vermillion-group"

  users = [
    aws_iam_user.red-exfil-s3-user-vermillion.name,
  ]

  group = aws_iam_group.red-exfil-s3-vermillion.name
}


###################################
# red  S3 access group and policies
###################################
resource "aws_iam_group" "red-exfil-s3-vermillion" {
  provider = aws.default
  name     = "${var.name-prefix}-vermillion"
}

resource "aws_iam_policy" "red-exfil-s3-policy-vermillion" {
  provider    = aws.default
  name        = "${var.name-prefix}-vermillion-policy"
  path        = "/"
  description = "${var.name-prefix} Vermillion Policy"

  policy = jsonencode({
    "Version" : "2012-10-17",
    "Statement" : [
      {
        "Sid" : "ListObjectsInBucket",
        "Effect" : "Allow",
        "Action" : ["s3:ListBucket"],
        "Resource" : ["arn:aws:s3:::${aws_s3_bucket.per-range-s3-vermillion.bucket}"]
      },
      {
        "Sid" : "AllObjectActions",
        "Effect" : "Allow",
        "Action" : "s3:*Object",
        "Resource" : ["arn:aws:s3:::${aws_s3_bucket.per-range-s3-vermillion.bucket}/*"]
      }
    ]
  })
  tags = merge(var.tags, { Name = "${var.name-prefix}-vermillion-policy" })
}

resource "aws_iam_group_policy_attachment" "red-exfil-s3_policy_vermillion" {
  provider   = aws.default
  group      = aws_iam_group.red-exfil-s3-vermillion.name
  policy_arn = aws_iam_policy.red-exfil-s3-policy-vermillion.arn
}
