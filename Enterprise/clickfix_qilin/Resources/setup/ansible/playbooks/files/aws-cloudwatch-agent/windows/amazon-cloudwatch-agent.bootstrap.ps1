# Enable error handling
$ErrorActionPreference = "Stop"
# Define paths
$configEnvFile = "C:\ProgramData\Amazon\AmazonCloudWatchAgent\Configs.env\amazon-cloudwatch-agent.json"
$configEnvPath = "C:\ProgramData\Amazon\AmazonCloudWatchAgent\Configs.env"
$configPath = "C:\ProgramData\Amazon\AmazonCloudWatchAgent\Configs"
# Check if the vars are defined in a file
# if (Test-Path $configEnvFile) {
#     . $configEnvFile
# }
# Check if they are defined using instance tags
if (-not $ENV_NAME) {
    # Get the AWS region from the instance metadata
    $region = (Invoke-RestMethod -Uri "http://169.254.169.254/latest/meta-data/placement/availability-zone").Substring(0, ((Invoke-RestMethod -Uri "http://169.254.169.254/latest/meta-data/placement/availability-zone").Length - 1))

    # Get the instance ID from the instance metadata
    $instanceId = Invoke-RestMethod -Uri "http://169.254.169.254/latest/meta-data/instance-id"

    # Get the tags for the instance
    $tags = aws ec2 describe-tags --no-verify-ssl --region $region --filters "Name=resource-id,Values=$instanceId" | ConvertFrom-Json

    # Extract specific tag values
    $vendorName = ($tags.Tags | Where-Object { $_.Key -eq "Vendor" }).Value
    $hostnameName = ($tags.Tags | Where-Object { $_.Key -eq "Hostname" }).Value
    $instanceName = ($tags.Tags | Where-Object { $_.Key -eq "Name" }).Value
}
# Make it easier to figure out what went wrong with some defaults
$vendorName = if ($vendorName) { $vendorName } else { "Vendor-default" }
$hostnameName = if ($hostnameName) { $hostnameName } else { "Hostname-Name" }
$instanceName = if ($instanceName) { $instanceName } else { "Instance-Name-default" }
# Copy the original unmanipulated agent config files from the special 'env.d' dir into the expected dir
Copy-Item -Path "$configEnvPath\*.json" -Destination $configPath -Force
# Substitute the placeholders
Get-ChildItem -Path "$configPath\*.json" | ForEach-Object {
    (Get-Content -Path $_.FullName) -replace 'VENDOR_NAME', $vendorName -replace 'HOSTNAME_NAME', $hostnameName -replace 'INSTANCE_NAME', $instanceName | Set-Content -Path $_.FullName
}
