# cloudtrail

Provisions a full AWS CloudTrail setup: a hardened S3 log bucket, an SNS -> SQS
notification path (for Splunk's SQS-based S3 input), and a multi-region trail.

## What it creates

- **S3 log bucket** — private (public access fully blocked), SSE-AES256
  encrypted, versioned, with a lifecycle rule that expires logs after
  `log_retention_days` (default 90 days) and cleans up noncurrent versions and
  incomplete multipart uploads. The bucket policy grants CloudTrail
  write/ACL-check access (scoped to this trail via `aws:SourceArn`) and denies
  any access over insecure (non-TLS) transport.
- **SNS topic** — CloudTrail publishes a notification here on every log
  delivery.
- **SQS queue + DLQ** (optional, `enable_sqs`, default `true`) — subscribed to
  the SNS topic, sized for Splunk's SQS-based S3 input to consume trail logs.
  Failed messages redrive to a dead-letter queue after 5 receives.
- **The trail** (`aws_cloudtrail.this`) — multi-region, includes global
  service events, log file validation enabled. Event logging is configured via
  advanced event selectors:
  - Always logs **Management events**.
  - Optionally logs **S3 data events**, either scoped to specific bucket ARNs
    (`s3_data_event_bucket_arns`) or for **all buckets except the trail's own
    log bucket** (`s3_data_events_all_buckets` — flagged as expensive).

## Inputs

| Name | Type | Default | Description |
|---|---|---|---|
| `name_prefix` | `string` | — | Prefix used for the trail, bucket, SNS topic, and SQS queue names. |
| `home_region` | `string` | — | Region the trail is created in. Must match the provider's region. |
| `log_retention_days` | `number` | `90` | Days before objects in the log bucket expire. |
| `force_destroy` | `bool` | `false` | Allow the log bucket to be destroyed even if it contains objects. |
| `enable_sqs` | `bool` | `true` | Create an SQS queue (+ DLQ) subscribed to the SNS topic, for Splunk's SQS-based S3 input. |
| `s3_data_event_bucket_arns` | `list(string)` | `[]` | Bucket ARNs to log object-level (data) events for. Do NOT include the trail's own log bucket. |
| `s3_data_events_all_buckets` | `bool` | `false` | Log object-level events for every bucket except the trail's own. Expensive. |

## Outputs

| Name | Description |
|---|---|
| `trail_arn` | ARN of the CloudTrail trail. |
| `bucket_name` | Name of the S3 log bucket. |
| `bucket_arn` | ARN of the S3 log bucket. |
| `sns_topic_arn` | ARN of the SNS topic CloudTrail publishes to. |
| `sqs_queue_url` | URL of the SQS queue (null if `enable_sqs` is `false`). |
| `sqs_queue_arn` | ARN of the SQS queue (null if `enable_sqs` is `false`). |
