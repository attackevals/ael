# Qilin Ransomware
This ransomware emulates Qilin, a ransomware-as-a-service (RaaS) written in Rust to perform encryption at scale on Windows OS host(s). The ransomware group, formerly known as Agenda, has been in operation since 2022.<sup>[1](https://www.hhs.gov/sites/default/files/qilin-threat-profile-tlpclear.pdf),[2](https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/),[3](https://www.trendmicro.com/en/research/25/j/agenda-ransomware-deploys-linux-variant-on-windows-systems.html),[4](https://www.halcyon.ai/blog/new-qilin-b-ransomware-variant-boasts-enhanced-encryption-and-defense-evasion),[5](https://www.picussecurity.com/resource/blog/qilin-ransomware),[6](https://www.ahnlab.com/en/contents/content-center/35984)</sup>

The emulated version has both an Encryption mode as well as a Decryption mode (debug build only) to make testing on a single system simpler.

## Performed Actions
* Requires a valid password supplied with invocation as an anti-sandbox measure. Must provide the `--pw` argument with the value `PLEASEEEEE!!!!!!` at runtime.<sup>[2](https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/),[3](https://www.trendmicro.com/en/research/25/j/agenda-ransomware-deploys-linux-variant-on-windows-systems.html),[4](https://www.halcyon.ai/blog/new-qilin-b-ransomware-variant-boasts-enhanced-encryption-and-defense-evasion),[5](https://www.picussecurity.com/resource/blog/qilin-ransomware),[6](https://www.ahnlab.com/en/contents/content-center/35984)</sup>
* Sets up threadpools for encryption.
* Impedes logging by clearing Windows Event Logs every 45 seconds, using `Get-WinEvent` and `[System.Diagnostics.Eventing.Reader.EventLogSession]::GlobalSession.ClearLog` invocated via Powershell<sup>[2](https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/),[4](https://www.halcyon.ai/blog/new-qilin-b-ransomware-variant-boasts-enhanced-encryption-and-defense-evasion),[5](https://www.picussecurity.com/resource/blog/qilin-ransomware),[6](https://www.ahnlab.com/en/contents/content-center/35984)</sup>
* Discovers hosts for lateral movement using the `ActiveDirectory` module import in Powershell - installing the module if not present<sup>[2](https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/),[5](https://www.picussecurity.com/resource/blog/qilin-ransomware)</sup>
    * Note: requires the `--spread` flag
* Modifies the registry to increase the amount of simultaneous allowed TCP/IP connections<[5](https://www.picussecurity.com/resource/blog/qilin-ransomware)</sup>
    * Note: requires the `--spread` flag
* Drops a copy of PsExec to disk under the name `m41c01m.exe`, used for remote propagation<sup>[1](https://www.hhs.gov/sites/default/files/qilin-threat-profile-tlpclear.pdf),[2](https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/),[5](https://www.picussecurity.com/resource/blog/qilin-ransomware),[6](https://www.ahnlab.com/en/contents/content-center/35984)</sup>
    * Note: requires the `--spread` flag
    * The PsExec binary is stored in `assets/psexec.exe` and is encrypted and embedded in the ransomware binary at build time.
* Impedes recovery by deleting Volume Shadow Copies<sup>[2](https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/),[4](https://www.halcyon.ai/blog/new-qilin-b-ransomware-variant-boasts-enhanced-encryption-and-defense-evasion),[5](https://www.picussecurity.com/resource/blog/qilin-ransomware),[6](https://www.ahnlab.com/en/contents/content-center/35984)</sup>
* Deletes shadow copies and disables the Volume Shadow Copy Service (VSS)<sup>[2](https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/),[4](https://www.halcyon.ai/blog/new-qilin-b-ransomware-variant-boasts-enhanced-encryption-and-defense-evasion),[5](https://www.picussecurity.com/resource/blog/qilin-ransomware),[6](https://www.ahnlab.com/en/contents/content-center/35984)</sup>
* Prepares a system for encryption by disabling services found in the Services_Blacklist (See Config section for more info)<sup>[2](https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/),[4](https://www.halcyon.ai/blog/new-qilin-b-ransomware-variant-boasts-enhanced-encryption-and-defense-evasion),[5](https://www.picussecurity.com/resource/blog/qilin-ransomware),[6](https://www.ahnlab.com/en/contents/content-center/35984)</sup>
* Enables symbolic links in the filesystem for easier file discovery via `fsutil`<sup>[2](https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/),[5](https://www.picussecurity.com/resource/blog/qilin-ransomware)</sup>
* Discovers mounted drives to build list of local encryption targets<sup>[4](https://www.halcyon.ai/blog/new-qilin-b-ransomware-variant-boasts-enhanced-encryption-and-defense-evasion),[5](https://www.picussecurity.com/resource/blog/qilin-ransomware)</sup>
* Encrypts files with AES-256-CTR, generating a unique key per-file (see the Ransomware Encryption section for more details). Encrypted files have a custom extension appended to their filename, based on the ransomware configuration.<sup>[1](https://www.hhs.gov/sites/default/files/qilin-threat-profile-tlpclear.pdf),[4](https://www.halcyon.ai/blog/new-qilin-b-ransomware-variant-boasts-enhanced-encryption-and-defense-evasion),[5](https://www.picussecurity.com/resource/blog/qilin-ransomware),[6](https://www.ahnlab.com/en/contents/content-center/35984)</sup>
* Drops a ransom note with payment instructions in directories.<sup>[2](https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/),[3](https://www.trendmicro.com/en/research/25/j/agenda-ransomware-deploys-linux-variant-on-windows-systems.html),[4](https://www.halcyon.ai/blog/new-qilin-b-ransomware-variant-boasts-enhanced-encryption-and-defense-evasion),[6](https://www.ahnlab.com/en/contents/content-center/35984)</sup>
* Defaces encrypted systems with a new wallpaper announcing the machine's encrypted status and directs the user to the `ransom.txt` file found in every processed directory<sup>[2](https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/),[6](https://www.ahnlab.com/en/contents/content-center/35984)</sup>
    * The wallpaper image is located at `assets/wallpaper.png`
* Further impedes recovery by overwriting the empty space on all mounted drives with a spawned child process of `cipher /w:`<sup>[5](https://www.picussecurity.com/resource/blog/qilin-ransomware)</sup>

## Ransomware Encryption
Files identified as valid targets, processed via the config, are placed into a multi-threaded queue where files are encrypted in parallel. This allows the encryption phase of the ransomware to execute in moments while encrypting en masse.

When a file is encrypted, the file contents are encrypted via AES-256-CTR with a random IV and key generated on a per-file basis. The AES key is base64-encoded and RSA-encrypted using a public RSA key stored within the ransomware.<sup>[1](https://www.hhs.gov/sites/default/files/qilin-threat-profile-tlpclear.pdf),[4](https://www.halcyon.ai/blog/new-qilin-b-ransomware-variant-boasts-enhanced-encryption-and-defense-evasion),[5](https://www.picussecurity.com/resource/blog/qilin-ransomware),[6](https://www.ahnlab.com/en/contents/content-center/35984)</sup> By asymmetrically encrypting the symmetric key, the files can only be recovered using the corresponding private key.

The files get stored on disk in the following format: `iv + encrypted contents + RSA-encrypted base64-encoded key`.

The public and private RSA keys for this emulated ransomware are found in the `assets/` subdirectory.

Note that encryption/decryption functionality in the source code has been removed to defang the ransomware for public release. To properly build the ransomware, users will need to implement the functionality themselves.

## Config
The ransomware uses a stored encrypted JSON config to customize its behavior during execution, located [here](./config/config.json). Not all fields of the config are actively used in the ransomware as assembled in this repo. Lines of the JSON are permitted to be empty.<sup>[2](https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/),[5](https://www.picussecurity.com/resource/blog/qilin-ransomware)</sup>

> NOTE: This emulated version of Qilin is presently built for a *blacklist* execution - meaning that it will target everything *except* items noted in the relevant config lines.

> NOTE: if adjusting the config values, the ransomware binary will need to be rebuilt.

Fields present in config: 
* `process_blacklist`: Process names which should **not** be killed as part of preparing for encryption
* `directory_blacklist`: Directory names which should **not** be processed for encryption
* `file_blacklist`: File names which should **not** be processed for encryption
* `file_extensions_blacklist`: File extensions of files which should **not** be processed for encryption
* `services_blacklist`: Service names which should **not** be stopped as part of preparing for impact
* `directory_whitelist`: Directories which **should** be targeted for encryption 
* `file_whitelist`: File names which **should** be targeted for encryption
* `file_extensions_whitelist`: File extensions of files which **should** be processed for encryption
* `encrypted_extensions`: File extension to be appended to the end of each file (e.g. `07L03e8F93`)

Sample config: 
```JSON
{
    "process_blacklist": ["vmms", "encsvc", "excel"],
    "directory_blacklist": ["windows", "system32", "admin$"],
    "file_blacklist": ["desktop.ini", "autorun.ini"],
    "file_extensions_blacklist": ["themepack", "nls", "diapkg", "msi"], 
    "services_blacklist": ["vmms"],
    "directory_whitelist": [],
    "file_whitelist": [],
    "file_extensions_whitelist": [],
    "encrypted_extensions": "8fi83j7c03"
}
```
## Logging
Logs are created in the directory `%temp%\BLOG\` with each thread independently logging actions to its own file. The lines are prefixed with various tags that denote the log level: `[INFO]` `[ERROR]` `[WARN]` and `[DEBUG]`.<sup>[2](https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/)</sup>

Each line is encrypted using AES-256 with the key `91f258221da23ff84762412be0e912724089aa8d46d44580962200076eb072e3`, and each log message has the following format:

`[Log level] [log timestamp in UTC] log message`

Persistent threads (always present on execution):
* `bThreadId(0)` contains the Main operations of the ransomware, tracking all activity related to primary execution. 
* `bThreadId(1)` contains logging for the thread responsible for wiping Windows Event Logs every 45 seconds.

## Building
To build Qilin (named `baryonyx` in the scenario), navigate to the project folder and use Cargo to create new binaries in the `target` folder that gets created from the project root directory. 

*Debug compile*: `cargo build --bin baryonyx --all-features`

*Release compile*: `cargo build --bin baryonyx --all-features --release`

## Args and Execution
Qilin uses command-line arguments passed at runtime to modify behavior in a few ways. The only *required* argument is `--pw` to pass the anti-sandbox measure and allow the rest of the ransomware to execute.

* `--pw`: Used to provide the password required for execution. **Required**
* `--spread`: Determines whether Qilin will propagate to lateral movement hosts. Requires a `true` or `false` supplied as a value. *Optional*, defaulting to `false`.
* `--dir`: Specify a single directory to be used as a target to limit encryption for testing purposes without causing significant destruction. *Optional*, defaulting to typical ransomware behavior, targeting all folders and disks.
* `--decrypt`: Decrypts the host's affected files for the sake of repeatability and testing. 

To execute Qilin only on the local host (no propagation):
```ps1
baryonyx.exe --pw PLEASEEEEE!!!!!!
```

To execute Qilin with propagation to other hosts on the network: 
```ps1
baryonyx.exe --pw PLEASEEEEE!!!!!! --spread true
```

## CTI Sources
1. https://www.hhs.gov/sites/default/files/qilin-threat-profile-tlpclear.pdf
2. https://blog.talosintelligence.com/uncovering-qilin-attack-methods-exposed-through-multiple-cases/
3. https://www.trendmicro.com/en/research/25/j/agenda-ransomware-deploys-linux-variant-on-windows-systems.html
4. https://www.halcyon.ai/blog/new-qilin-b-ransomware-variant-boasts-enhanced-encryption-and-defense-evasion
5. https://www.picussecurity.com/resource/blog/qilin-ransomware
6. https://www.ahnlab.com/en/contents/content-center/35984
