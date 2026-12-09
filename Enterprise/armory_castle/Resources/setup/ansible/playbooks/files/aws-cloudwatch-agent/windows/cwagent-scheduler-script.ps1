$action = New-ScheduledTaskAction -Execute "powershell.exe" -Argument "-File C:\deploy\CWAgent\amazon-cloudwatch-agent.bootstrap.ps1"
$trigger = New-ScheduledTaskTrigger -AtStartup
$principal = New-ScheduledTaskPrincipal -UserId "SYSTEM" -LogonType ServiceAccount -RunLevel Highest
$settings = New-ScheduledTaskSettingsSet -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries -StartWhenAvailable
Register-ScheduledTask -TaskName "StartAmazonCloudWatchAgentBootstrap" -Action $action -Trigger $trigger -Principal $principal -Settings $settings
