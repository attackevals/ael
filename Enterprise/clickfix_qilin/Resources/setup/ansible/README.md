---
tags: [infrastructure, enterprise2026, ansible, configuration]
label: Configuration Overview
order: 0
icon: "../assets/ansible.svg"
---

# Ansible Configuration Overview

The following is an overview of configurations (i.e., Ansible playbooks) applied to Enterprise 2026 infrastructure.

In `terraform/enterpriseround8/`, please run `make create-vpn-profiles` to generate OpenVPN profiles. These are stored as `.zip` files in `terraform/enterpriseround8/publish/`. Please use these to connect to your range and run host-based configurations.

## Table of Contents
- [Roles](#roles)
- [Playbooks](#playbooks)
- [Reusable Tasks](#reusable-tasks)

---


## Roles

### `authentik`

#### Tasks

##### [`tasks/aws-authentication.yml`](roles/authentik/tasks/aws-authentication.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| configure AWS session property mapping | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| query AWS property mapping ids | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| query nameid property mapping ids | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| query authentik authorization flow UUID | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| set auth flow uuid | set_fact | shortname, dc, domain_name, tld, post_deploy |
| query authentik invalidation flow UUID | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| set invalidation flow uuid | set_fact | shortname, dc, domain_name, tld, post_deploy |
| query certificates | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| Create SAML provider for AWS | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| query saml provider | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| Update AWS Provider in Authentik | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| Create AWS Application in Authentik | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| query cloud admin group to fetch uuid and attributes | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| Set aws_role item (admin) | set_fact | shortname, dc, domain_name, tld, post_deploy |
| Add aws_role to attributes dict (admin) | set_fact | shortname, dc, domain_name, tld, post_deploy |
| Update Cloud Admin group in Authentik | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| query vendor group to fetch uuid and attributes | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| Set aws_role item (vendor) | set_fact | shortname, dc, domain_name, tld, post_deploy |
| Add aws_role to attributes dict (vendor) | set_fact | shortname, dc, domain_name, tld, post_deploy |
| Update Vendor group in Authentik | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |

##### [`tasks/aws-postdeploy.yml`](roles/authentik/tasks/aws-postdeploy.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| configure AWS role property mapping | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| query AWS property role map ids | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| update AWS role property mapping | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |

##### [`tasks/ldap-source.yml`](roles/authentik/tasks/ldap-source.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| configure LDAP source | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| query AD property mappings | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| set AD property mappings | set_fact | shortname, dc, domain_name, tld, post_deploy |
| query property for email | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| set property mapping for mail | set_fact | shortname, dc, domain_name, tld, post_deploy |
| query property for ldap groups | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| update LDAP source | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |

##### [`tasks/main.yml`](roles/authentik/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Create directories | file | shortname, dc, domain_name, tld, post_deploy |
| Create Authentik docker-compose.yml | template | shortname, dc, domain_name, tld, post_deploy |
| Move authentik cert | copy | shortname, dc, domain_name, tld, post_deploy |
| Move authentik key | copy | shortname, dc, domain_name, tld, post_deploy |
| Start Authentik | [community.docker.docker_compose_v2](https://docs.ansible.com/projects/ansible/latest/collections/community/docker/docker_compose_v2_module.html) | shortname, dc, domain_name, tld, post_deploy |
| Wait for Authentik to be ready | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| debug | debug | shortname, dc, domain_name, tld, post_deploy |
| Configure LDAP source | [ansible.builtin.include_tasks](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/include_tasks_module.html) | shortname, dc, domain_name, tld, post_deploy |
| query built-in brand | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| change default brand | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| query certificates | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| create brand | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| query brands | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| update brand to default | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) | shortname, dc, domain_name, tld, post_deploy |
| Finalize AWS authentication | [ansible.builtin.include_tasks](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/include_tasks_module.html) | shortname, dc, domain_name, tld, post_deploy |
| Configure AWS authentication | [ansible.builtin.include_tasks](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/include_tasks_module.html) | shortname, dc, domain_name, tld, post_deploy |

### `awscli`

#### Tasks

##### [`tasks/main.yml`](roles/awscli/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Install awscli windows | win_chocolatey |  |
| Install awscli linux | package |  |

### `certs`

#### Tasks

##### [`tasks/main.yml`](roles/certs/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Create CA directory | [ansible.builtin.file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/file_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Create cfssl config directory | [ansible.builtin.file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/file_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Template CA configuration | [ansible.builtin.template](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/template_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Template CA CSR configuration | [ansible.builtin.template](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/template_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Generate CA certificate | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Create site directories | file | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Template server CSR configurations | [ansible.builtin.template](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/template_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Generate server certificates | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |

##### [`tasks/openssl-main.yml`](roles/certs/tasks/openssl-main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Create CA directory | file | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Generate CA private key | openssl_privatekey | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Generate CA CSR | openssl_csr | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Self-sign CA certificate | [community.crypto.x509_certificate](https://docs.ansible.com/projects/ansible/latest/collections/community/crypto/x509_certificate_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Create CA crt in pem format | [community.crypto.x509_certificate_convert](https://docs.ansible.com/projects/ansible/latest/collections/community/crypto/x509_certificate_convert_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Create site directories | file | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Generate target certificate private key | openssl_privatekey | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Generate ext template | template | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Generate target CSR | command | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Sign certificate with CA | [community.crypto.x509_certificate](https://docs.ansible.com/projects/ansible/latest/collections/community/crypto/x509_certificate_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Sync certs to s3 | [community.aws.s3_sync](https://docs.ansible.com/projects/ansible/latest/collections/community/aws/s3_sync_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |

### `certs_crl`

#### Tasks

##### [`tasks/crl.yml`](roles/certs_crl/tasks/crl.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Create CRL directory | [ansible.builtin.file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/file_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Template CRL configuration | [ansible.builtin.template](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/template_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Generate initial CRL | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Install nginx for CRL hosting | [ansible.builtin.package](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/package_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Configure nginx for CRL hosting | [ansible.builtin.template](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/template_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Create cron job for CRL regeneration | [ansible.builtin.cron](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/cron_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Ensure nginx is started and enabled | [ansible.builtin.service](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/service_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |

##### [`tasks/main.yml`](roles/certs_crl/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| _No tasks_ | | |

##### [`tasks/regenerate-crl.yml`](roles/certs_crl/tasks/regenerate-crl.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Update CRL number in config | [ansible.builtin.template](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/template_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |
| Regenerate CRL manually | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |

#### Handlers

##### [`handlers/main.yml`](roles/certs_crl/handlers/main.yml)

| Handler Name | Module | Variables |
|-----------|--------|-----------|
| restart nginx | [ansible.builtin.service](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/service_module.html) | cfssl_base_dir, certs_folder, ca_common_name, ca_country_name, ca_locality_name, ca_organization_name, ca_state_or_province_name, ca_cert_name, cert_domains, ca_domain, ca_crl_url, crl_enabled, crl_dir, crl_filename, crl_days, crl_nginx_port, crl_nginx_server_name |

### `certs_sync`

#### Tasks

##### [`tasks/main.yml`](roles/certs_sync/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Create certs dir | [ansible.builtin.file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/file_module.html) |  |
| Pull from AWS | [ansible.builtin.command](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/command_module.html) |  |
| Push to AWS (complete two way sync) | [ansible.builtin.command](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/command_module.html) |  |

### `disable-defender`

#### Tasks

##### [`tasks/main.yml`](roles/disable-defender/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Disable windows defender | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) | registry_keys |

### `evals_ad_domain`

#### Tasks

##### [`tasks/main.yml`](roles/evals_ad_domain/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| CREATE Windows Domain {{ domain_info.dns_domain_name }} | [microsoft.ad.domain](https://docs.ansible.com/projects/ansible/latest/collections/microsoft/ad/domain_module.html) |  |
| Delay-start WinRM after system has booted and works reliably | [ansible.windows.win_service](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_service_module.html) |  |
| Configure AD Server DNS | [ansible.windows.win_dns_client](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_dns_client_module.html) |  |
| set dns forwarder to use range dns | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) |  |
| CREATE groups for scenario | [microsoft.ad.group](https://docs.ansible.com/projects/ansible/latest/collections/microsoft/ad/group_module.html) |  |
| CREATE Domain Users | [microsoft.ad.user](https://docs.ansible.com/projects/ansible/latest/collections/microsoft/ad/user_module.html) |  |
| Debug user creation | [ansible.builtin.debug](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/debug_module.html) |  |
| Create domain dns records | [ansible.windows.win_dns_record](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_dns_record_module.html) |  |
| Enable network sharing | win_shell |  |

#### Handlers

##### [`handlers/main.yml`](roles/evals_ad_domain/handlers/main.yml)

| Handler Name | Module | Variables |
|-----------|--------|-----------|
| _No handlers_ | | |

### `evals_exchange`

#### Tasks

##### [`tasks/ludus-download-exchange-2016.yml`](roles/evals_exchange/tasks/ludus-download-exchange-2016.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Create /opt/ludus/resources/iso directory if it doesn't exist | [ansible.builtin.file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/file_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Check if Exchange 2016 ISO exists | [ansible.builtin.stat](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/stat_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Downloading EXCHANGE 2016 ISO - This will take a while | [ansible.builtin.get_url](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/get_url_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Check if EXCHANGE 2016 ISO exists on host | [ansible.windows.win_stat](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_stat_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Copy Exchange ISO to windows host | [ansible.windows.win_copy](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_copy_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |

##### [`tasks/ludus-download-exchange-2019.yml`](roles/evals_exchange/tasks/ludus-download-exchange-2019.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Check if EXCHANGE ISO exists on host | [ansible.windows.win_stat](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_stat_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| get exchange url from s3 | [amazon.aws.s3_object](https://docs.ansible.com/projects/ansible/latest/collections/amazon/aws/s3_object_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| ensure destination directory exists | [ansible.windows.win_file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_file_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Download exchange to specified path | [ansible.windows.win_get_url](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_get_url_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |

##### [`tasks/ludus-exchange-2016-install.yml`](roles/evals_exchange/tasks/ludus-exchange-2016-install.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Mount Exchange 2016 ISO | [community.windows.win_disk_image](https://docs.ansible.com/projects/ansible/latest/collections/community/windows/win_disk_image_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Prepare Schema | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Prepare Active Directory | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Install Exchange 2016 | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Unmount ISO | [community.windows.win_disk_image](https://docs.ansible.com/projects/ansible/latest/collections/community/windows/win_disk_image_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Remove ISO file | [ansible.windows.win_file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_file_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |

##### [`tasks/ludus-exchange-2019-install.yml`](roles/evals_exchange/tasks/ludus-exchange-2019-install.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Mount Exchange ISO | [community.windows.win_disk_image](https://docs.ansible.com/projects/ansible/latest/collections/community/windows/win_disk_image_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Prepare Schema | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Prepare Active Directory | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Install Exchange | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Unmount ISO | [community.windows.win_disk_image](https://docs.ansible.com/projects/ansible/latest/collections/community/windows/win_disk_image_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Remove ISO file | [ansible.windows.win_file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_file_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |

##### [`tasks/ludus-exchange-pre.yml`](roles/evals_exchange/tasks/ludus-exchange-pre.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Check if pre-req installation is completed | win_stat | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Install Windows features properly | [ansible.windows.win_feature](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_feature_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Enable Windows optional features | win_shell | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Install .NET Framework | win_package | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Reboot after installing .NET Framework 4.8 | win_reboot | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Wait for the machine to be up after reboot | wait_for_connection | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Install Visual C++ Redistributable for Visual Studio 2013 | win_package | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Reboot after installing Visual C++ Redistributable for Visual Studio 2013 | win_reboot | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| The IIS URL Rewrite Module is required with Exchange Server 2016 CU22 and Exchange Server 2019 CU11 or later | win_package | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Install Unified Communications Managed API 4.0 Runtime. | win_package | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| reboot after installing Unified Communications Managed API 4.0 Runtime | win_reboot | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Wait for the machine to be up after reboot | wait_for_connection | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Install Windows features ADLDS Exchange Transport Hub | win_shell | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Create file marker for pre-req installation completion | win_shell | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Reboot the system | win_reboot | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Wait for the machine to be up after reboot | wait_for_connection | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |

##### [`tasks/ludus-exchange-rights.yml`](roles/evals_exchange/tasks/ludus-exchange-rights.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Ensure domainadmin is part of Enterprise Admins | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Ensure domainadmin is part of Schema Admins | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |

##### [`tasks/ludus_sendconnector.yml`](roles/evals_exchange/tasks/ludus_sendconnector.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Alert if send_connector_smtpserver is not set or empty | [ansible.builtin.debug](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/debug_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Get Send Connector information | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Check if Send Connector exists | set_fact | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Display result | debug | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Configure Send Connector | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |

##### [`tasks/main.yml`](roles/evals_exchange/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Check if Exchange is installed | win_service | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Download Exchange ISO for Windows Server 2016 | [ansible.builtin.include_tasks](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/include_tasks_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Download Exchange ISO for Windows Server 2019 | [ansible.builtin.include_tasks](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/include_tasks_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Ludus Exchange Server features to be installed | [ansible.builtin.include_tasks](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/include_tasks_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Install Exchange Server for Windows Server 2016 | [ansible.builtin.include_tasks](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/include_tasks_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Install Exchange Server for Windows Server 2016 | [ansible.builtin.include_tasks](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/include_tasks_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Install Exchange Server for Windows Server 2019 | [ansible.builtin.include_tasks](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/include_tasks_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |
| Run the send connector task | [ansible.builtin.include_tasks](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/include_tasks_module.html) | ludus_install_directory, exchange_dotnet_install_path, vcredist2013_install_path, rewrite_module_path, ucma_runtime_path, ludus_exchange_iso_directory, ludus_exchange_iso_url, ludus_exchange2016_iso_url, ludus_exchange_domain, ludus_exchange_dc, ludus_exchange_host, ludus_exchange_domain_username, ludus_exchange_domain_password, ludus_os_version, exchange_prereqs_complete_file, send_connector_name, send_connector_smtpserver, send_connector_address_spaces, send_connector_source_transport_servers, s3_bucket, s3_filename |

### `ftp_setup`

#### Tasks

##### [`tasks/main.yml`](roles/ftp_setup/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Create FTP users | [ansible.builtin.user](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/user_module.html) | ftp_srv_dir, ftp_user, ftp_users, ftp_passive_min_port, ftp_passive_max_port, use_ftp_redirector, ftp_redirector_ip |
| Configure VSFTPD | [ansible.builtin.template](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/template_module.html) | ftp_srv_dir, ftp_user, ftp_users, ftp_passive_min_port, ftp_passive_max_port, use_ftp_redirector, ftp_redirector_ip |
| Create FTP directories | [ansible.builtin.file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/file_module.html) | ftp_srv_dir, ftp_user, ftp_users, ftp_passive_min_port, ftp_passive_max_port, use_ftp_redirector, ftp_redirector_ip |
| Enable and Restart VSFTP service | [ansible.builtin.systemd](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/systemd_module.html) | ftp_srv_dir, ftp_user, ftp_users, ftp_passive_min_port, ftp_passive_max_port, use_ftp_redirector, ftp_redirector_ip |


### `guacamole`

#### Tasks

##### [`tasks/main.yml`](roles/guacamole/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| query authentik authorization flow UUID | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) |  |
| set auth flow uuid | set_fact |  |
| query authentik authentication flow UUID | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) |  |
| set authentication flow uuid | set_fact |  |
| query authentik invalidation flow UUID | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) |  |
| set invalidation flow uuid | set_fact |  |
| Create OIDC Provider for Guacamole | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) |  |
| query oidc provider | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) |  |
| query scope mappings | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) |  |
| query certificates | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) |  |
| Update Guacamole Provider in Authentik | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) |  |
| Create Guacamole Application in Authentik | [ansible.builtin.uri](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/uri_module.html) |  |
| set secret | set_fact |  |
| Create Guacamole directories | file |  |
| Create Guacamole docker-compose.yml | template |  |
| Upload prepare script | [ansible.builtin.copy](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/copy_module.html) |  |
| Run prepare script | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |  |
| Create nginx template | template |  |
| Move guac key | [ansible.builtin.copy](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/copy_module.html) |  |
| Move guac certs | copy |  |
| Move root cert | copy |  |
| Start Guacamole | [community.docker.docker_compose_v2](https://docs.ansible.com/projects/ansible/latest/collections/community/docker/docker_compose_v2_module.html) |  |
| Add trusted ca cert to guac | [community.docker.docker_container_exec](https://docs.ansible.com/projects/ansible/latest/collections/community/docker/docker_container_exec_module.html) |  |

### `postfix`

#### Tasks

##### [`tasks/main.yml`](roles/postfix/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| _No tasks_ | | |

### `powershell_logging`

#### Tasks

##### [`tasks/main.yml`](roles/powershell_logging/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Create PowerShell logging directory on domain controller | win_file | domain_controller_group_name, powershell_logging_gpo_name, powershell_logging_gpo_comment, powershell_logging_dir, powershell_logging_flag_file, blue_team_flag_file |
| Create PowerShell logging GPO | win_shell | domain_controller_group_name, powershell_logging_gpo_name, powershell_logging_gpo_comment, powershell_logging_dir, powershell_logging_flag_file, blue_team_flag_file |
| Display GPO creation result | debug | domain_controller_group_name, powershell_logging_gpo_name, powershell_logging_gpo_comment, powershell_logging_dir, powershell_logging_flag_file, blue_team_flag_file |
| Force Group Policy update on all domain computers | win_shell | domain_controller_group_name, powershell_logging_gpo_name, powershell_logging_gpo_comment, powershell_logging_dir, powershell_logging_flag_file, blue_team_flag_file |
| Display GPUpdate result | debug | domain_controller_group_name, powershell_logging_gpo_name, powershell_logging_gpo_comment, powershell_logging_dir, powershell_logging_flag_file, blue_team_flag_file |

### `s3_user_key_management`

#### Tasks

##### [`tasks/create_user_output.yml`](roles/s3_user_key_management/tasks/create_user_output.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Check if IAM user exists | [amazon.aws.iam_user_info](https://docs.ansible.com/projects/ansible/latest/collections/amazon/aws/iam_user_info_module.html) |  |
| Debug IAM user info result | debug |  |
| Create new access key for user | [amazon.aws.iam_access_key](https://docs.ansible.com/projects/ansible/latest/collections/amazon/aws/iam_access_key_module.html) |  |
| Set active access key variables | set_fact |  |
| Validate access key by listing bucket using aws CLI | [ansible.builtin.command](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/command_module.html) |  |
| Ensure key staging directory exists | [ansible.builtin.file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/file_module.html) |  |
| Create enriched CSV file | template |  |
| Upload CSV to S3 | [amazon.aws.aws_s3](https://docs.ansible.com/projects/ansible/latest/collections/amazon/aws/aws_s3_module.html) |  |
| Log skipped IAM user | debug |  |

##### [`tasks/main.yml`](roles/s3_user_key_management/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Build vendor loop list | set_fact |  |
| Include create_user_output for each defined vendor from Terraform | include_tasks |  |
| Check if key staging directory exists | [ansible.builtin.stat](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/stat_module.html) |  |
| Remove key staging directory | [ansible.builtin.file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/file_module.html) |  |

### `s3file_staging`

#### Tasks

##### [`tasks/main.yml`](roles/s3file_staging/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Create unique temporary staging directory | tempfile | source_bucket, source_path_prefix, source_path_suffix, dest_cloud_bucket, CrossAccountAccess_arn, Cloud_Protections_arn, cloud_detections_arn, target_account, source_cloud_directories, protections_cloud_files |
| Download directories from source bucket using sync | shell | source_bucket, source_path_prefix, source_path_suffix, dest_cloud_bucket, CrossAccountAccess_arn, Cloud_Protections_arn, cloud_detections_arn, target_account, source_cloud_directories, protections_cloud_files |
| Assume CrossAccountAccess from cloud_management | shell | source_bucket, source_path_prefix, source_path_suffix, dest_cloud_bucket, CrossAccountAccess_arn, Cloud_Protections_arn, cloud_detections_arn, target_account, source_cloud_directories, protections_cloud_files |
| Parse credentials from CrossAccountAccess assume-role | set_fact | source_bucket, source_path_prefix, source_path_suffix, dest_cloud_bucket, CrossAccountAccess_arn, Cloud_Protections_arn, cloud_detections_arn, target_account, source_cloud_directories, protections_cloud_files |
| Assume target account role using CrossAccountAccess credentials | shell | source_bucket, source_path_prefix, source_path_suffix, dest_cloud_bucket, CrossAccountAccess_arn, Cloud_Protections_arn, cloud_detections_arn, target_account, source_cloud_directories, protections_cloud_files |
| Parse credentials for target account role | set_fact | source_bucket, source_path_prefix, source_path_suffix, dest_cloud_bucket, CrossAccountAccess_arn, Cloud_Protections_arn, cloud_detections_arn, target_account, source_cloud_directories, protections_cloud_files |
| Use assumed role credentials to get new identity | shell | source_bucket, source_path_prefix, source_path_suffix, dest_cloud_bucket, CrossAccountAccess_arn, Cloud_Protections_arn, cloud_detections_arn, target_account, source_cloud_directories, protections_cloud_files |
| Upload directories to destination bucket using sync | shell | source_bucket, source_path_prefix, source_path_suffix, dest_cloud_bucket, CrossAccountAccess_arn, Cloud_Protections_arn, cloud_detections_arn, target_account, source_cloud_directories, protections_cloud_files |
| Clean up staging directory | file | source_bucket, source_path_prefix, source_path_suffix, dest_cloud_bucket, CrossAccountAccess_arn, Cloud_Protections_arn, cloud_detections_arn, target_account, source_cloud_directories, protections_cloud_files |

### `ssm_hybrid_activation`

#### Tasks

##### [`tasks/debian.yml`](roles/ssm_hybrid_activation/tasks/debian.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Install snapd | package | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Start snapd service | systemd | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Wait for snapd service to start | wait_for | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Install SSM agent snap | snap | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Check SSM agent installation method | stat | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Set SSM agent path and service name for Snap | set_fact | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Set SSM agent path and service name for traditional install | set_fact | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Create SSM config directory | file | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Stop SSM agent service before registration | systemd | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Force clear existing SSM registration | command | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Clear SSM registration data files | file | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Register the Linux instance with SSM | expect | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Start SSM agent service | systemd | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |

##### [`tasks/linux.yml`](roles/ssm_hybrid_activation/tasks/linux.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Install snapd | package | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Start snapd service | systemd | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Wait for snapd service to start | wait_for | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Install SSM agent snap | snap | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Check SSM agent installation method | stat | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Set SSM agent path and service name for Snap | set_fact | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Set SSM agent path and service name for traditional install | set_fact | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Create SSM config directory | file | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Stop SSM agent service before registration | systemd | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Force clear existing SSM registration | command | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Clear SSM registration data files | file | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Register the Linux instance with SSM | expect | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Start SSM agent service | systemd | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |

##### [`tasks/main.yml`](roles/ssm_hybrid_activation/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Perform SSM hybrid activation | include_tasks | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |

##### [`tasks/windows.yml`](roles/ssm_hybrid_activation/tasks/windows.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Check if SSM Agent is installed on Windows | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Check if SSM agent is already registered | win_stat | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Clear any pre-existing the Windows instance with SSM | win_command | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Register the Windows instance with SSM | win_command | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |
| Restart SSM agent service | win_service | ssm_activation_code, ssm_activation_id, ssm_region, ssm_agent_download_url |

### `windows_remote_desktop_session_host`

#### Tasks

##### [`tasks/main.yml`](roles/windows_remote_desktop_session_host/tasks/main.yml)

| Task Name | Module | Variables |
|-----------|--------|-----------|
| Install RDS Session Host role | [ansible.windows.win_feature](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_feature_module.html) | licensing_server_ad_group |
| Install RDS Licensing Server role | [ansible.windows.win_feature](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_feature_module.html) | licensing_server_ad_group |
| Reboot if required | [ansible.windows.win_reboot](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_reboot_module.html) | licensing_server_ad_group |
| Set RDS licensing mode (Per User) | win_regedit | licensing_server_ad_group |

## Reusable Tasks

### `add-local-admin-groups.yml`
**Required Variables:** `domain_shortname, admin_group`

| Task Name | Module |
|-----------|--------|
| Add domain admins to local admin | [ansible.windows.win_group_membership](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_group_membership_module.html) |

### `configure-addc-gpo.yml`
**Required Variables:** `deploy_dir, gpo_src_dir, gpo_dst_dir, evals_range, domain_shortname, domain_tld`

| Task Name | Module |
|-----------|--------|
| Verify package hashes before deployment | shell |
| Create directory for gpo setup files: {{ deploy_dir }} | [ansible.windows.win_file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_file_module.html) |
| Create NuGet provider directory | [ansible.windows.win_file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_file_module.html) |
| Copy NuGet provider DLL | [ansible.windows.win_copy](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_copy_module.html) |
| Copy GPOTools archive | [ansible.windows.win_copy](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_copy_module.html) |
| Extract GPOTools module | [community.windows.win_unzip](https://docs.ansible.com/projects/ansible/latest/collections/community/windows/win_unzip_module.html) |
| Verify module installation | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) |
| Copy gpo folder to DC: {{ gpo_src_dir }} | [ansible.windows.win_copy](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_copy_module.html) |
| Restore GPO policies in: {{ gpo_dst_dir }} | win_shell |
| Link GPO policies | win_shell |
| Cleanup | [ansible.windows.win_file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_file_module.html) |

### `configure-and-join-domain-linux.yml`
**Required Variables:** `domain_admin_user, domain_admin_pass, domain_dns_name, tuned_profile`

| Task Name | Module |
|-----------|--------|
| Install packages required for AD and some useful tools | [ansible.builtin.apt](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/apt_module.html) |
| Check if /etc/sssd/sssd.conf exists | stat |
| Copy default sssd.conf if missing | copy |
| Disable Kerberos reverse dns during domain join | [ansible.builtin.copy](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/copy_module.html) |
| Set hostname | [ansible.builtin.hostname](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/hostname_module.html) |
| Add ADDC to /etc/resolv.conf | [ansible.builtin.lineinfile](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/lineinfile_module.html) |
| Remove entry in /etc/hosts | [ansible.builtin.lineinfile](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/lineinfile_module.html) |
| Ensure hostname and fqdn set in /etc/hosts | [ansible.builtin.lineinfile](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/lineinfile_module.html) |
| Join the AD domain | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |
| See the Results from Joining | debug |
| Check the AD join result | fail |
| Validate the AD join | [ansible.builtin.command](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/command_module.html) |
| Check the validation result | fail |
| install sudo configuration | [ansible.builtin.copy](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/copy_module.html) |
| allow password auth for domain users over ssh | [ansible.builtin.copy](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/copy_module.html) |
| Enable home dir creation on first login | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |
| See the result from configuring mkhomedir | debug |
| Permit domain logins | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |
| Allow user Login without FQDN | lineinfile |
| add gpo disable login configuration to sssd config | lineinfile |
| restart sssd | [ansible.builtin.systemd](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/systemd_module.html) |
| check tuned profile | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |
| set tuned profile | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |

### `configure-and-join-domain-win-all.yml`
**Required Variables:** `ad_ip_addr, domain_dns_name, domain_shortname, domain_admin_user, domain_admin_pass`

| Task Name | Module |
|-----------|--------|
| Configure DNS to use AD Server | [ansible.windows.win_dns_client](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_dns_client_module.html) |
| Join AD Domain | [microsoft.ad.membership](https://docs.ansible.com/projects/ansible/latest/collections/microsoft/ad/membership_module.html) |
| Add domain admins to local admin | [ansible.windows.win_group_membership](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_group_membership_module.html) |
| Add admins and users to RDP group | [ansible.windows.win_group_membership](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_group_membership_module.html) |
| Enable network sharing | win_shell |

### `configure-choco-mirror.yml`
**Required Variables:** `choco_mirror_url`

| Task Name | Module |
|-----------|--------|
| Check if Chocolatey install is valid | [ansible.windows.win_stat](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_stat_module.html) |
| Check if Chocolatey directory exists | [ansible.windows.win_stat](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_stat_module.html) |
| Remove corrupt/partial Chocolatey installation | [ansible.windows.win_file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_file_module.html) |
| Install chocolatey | [chocolatey.chocolatey.win_chocolatey](https://docs.ansible.com/projects/ansible/latest/collections/chocolatey/chocolatey/win_chocolatey_module.html) |
| Remove the default public source | [chocolatey.chocolatey.win_chocolatey_source](https://docs.ansible.com/projects/ansible/latest/collections/chocolatey/chocolatey/win_chocolatey_source_module.html) |
| Add new internal source | [chocolatey.chocolatey.win_chocolatey_source](https://docs.ansible.com/projects/ansible/latest/collections/chocolatey/chocolatey/win_chocolatey_source_module.html) |

### `disable-defender-task.yml`
**Required Variables:** `None`

| Task Name | Module |
|-----------|--------|
| Disable scheduled defender scan | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable defender redux | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) |
| Disable maintenance scheduler | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable Defender Security Center notifications | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable Defender enhanced notifications (policy) | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable Security and Maintenance toast notification | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Remove existing Windows Defender policy key | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable fast service startup | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable anti-spyware | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable antivirus | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable special running modes | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable service keep alive | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable potentially unwanted software detection | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable behavior monitoring | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable IOAV protection | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable on-access protection | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable real-time monitoring | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable routinely taking action | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable scan on real-time enable | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable enhanced notifications reporting | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable block at first seen | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable SpyNet reporting | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Set sample submission consent to never send | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable Defender API logger | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable Defender audit logger | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Remove SecurityHealth from StartupApproved run key | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Remove SecurityHealth from Run key | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Remove Defender context menu handler for files | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Remove Defender context menu handler for directories | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Remove Defender context menu handler for drives | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable WdFilter driver | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable WdNisDrv driver | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable WdNisSvc service | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable WinDefend service | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable defender spyware | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable defender antivirus | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable Domain firewall via policy | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable Private firewall via policy | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable Public firewall via policy | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Uninstall Windows Defender (servers) | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) |
| Disable Windows Defender (desktops) | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) |
| Reboot Windows machine | ansible.builtin.win_reboot → [ansible.windows.win_reboot](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_reboot_module.html) |

### `firefox-win-client-setup.yml`
**Required Variables:** `None`

| Task Name | Module |
|-----------|--------|
| install firefox | win_chocolatey |
| Disable automatic firefox updates | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable firefox default browser check | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |
| Disable firefox first run | [ansible.windows.win_regedit](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_regedit_module.html) |

### `fix-domain-user-name-display.yml`
**Required Variables:** `domain_users, domain_info.dns_domain_name`

| Task Name | Module |
|-----------|--------|
| Update Domain Users to display first and last name | [microsoft.ad.user](https://docs.ansible.com/projects/ansible/latest/collections/microsoft/ad/user_module.html) |

### `fix-mac-dns-and-groups.yml`
**Required Variables:** `ad_ip_addr, mac_admin_group1, mac_admin_group2, admin_user, domain_shortname, ard_admin_group, name, name, name, name`

| Task Name | Module |
|-----------|--------|
| Install setdns script | template |
| Install setdns launch daemon configuration | template |
| unload setdns launch daemon (in case already loaded) | shell |
| Enable setdns launch daemon | shell |
| Load setdns launch daemon | shell |
| Set DNS configuration for all network interfaces | shell |
| Display setdns result | debug |
| Check that {{ mac_admin_group1 }} group from Active Directory is resolvable | [ansible.builtin.command](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/command_module.html) |
| Debug the output (optional) | debug |
| add ad admin groups explicitly to local admin group {{ mac_admin_group1 }} | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |
| add ad admin groups explicitly to local admin group {{ mac_admin_group1 }} | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |
| add ad admin groups explicitly to local admin group {{ mac_admin_group2 }} | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |
| add ad admin groups explicitly to local admin group {{ mac_admin_group2 }} | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |

### `fix-rdp.yml`
**Required Variables:** `ad_domain, ad_user, ad_pass`

| Task Name | Module |
|-----------|--------|
| Repairing Domain Trust to {{ ad_domain }} | ansible.builtin.win_shell → [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) |
| Delete PSCrendential Automations | ansible.builtin.win_shell → [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) |

### `fix-win-expired-logins.yml`
**Required Variables:** `None`

| Task Name | Module |
|-----------|--------|
| Ensure devadmin does not expire | [ansible.windows.win_user](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_user_module.html) |

### `kali-firefox-trust-ca.yml`
**Required Variables:** `cert_name, cert_path, ca_cert_name`

| Task Name | Module |
|-----------|--------|
| create firefox policy directory | [ansible.builtin.file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/file_module.html) |
| copy firefox policy file | [ansible.builtin.template](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/template_module.html) |
| install libnss3-tools for certutil | [ansible.builtin.apt](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/apt_module.html) |
| add certificate to chrome nss database for all users | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |

### `kali-xfce-disable-screenlock.yml`
**Required Variables:** `None`

| Task Name | Module |
|-----------|--------|
| Get list of home directories | [ansible.builtin.find](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/find_module.html) |
| Create XFCE config directories | [ansible.builtin.file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/file_module.html) |
| Configure power manager settings | [ansible.builtin.copy](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/copy_module.html) |
| Configure screensaver settings | [ansible.builtin.copy](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/copy_module.html) |

### `prepop-profile-directories.yml`
**Required Variables:** `prepop_domain_users, office_dest_prefix, office_cfg_dest_dir, office_cfg_src_file, office_cfg_filename`

| Task Name | Module |
|-----------|--------|
| Create profile directories if they do not exist | [community.windows.win_user_profile](https://docs.ansible.com/projects/ansible/latest/collections/community/windows/win_user_profile_module.html) |
| Create directory for office profile dir | [ansible.windows.win_file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_file_module.html) |
| Upload office configuration to profile | [ansible.windows.win_copy](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_copy_module.html) |

### `redirect-setup.yml`
**Required Variables:** `None`

| Task Name | Module |
|-----------|--------|
| Copy resolv dns configuration | template |
| Install redirector deps and useful tools | [ansible.builtin.apt](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/apt_module.html) |
| Get primary interface MAC | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |
| Get primary interface IPs | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |
| Get all interface MACs | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |
| Initialize local IPs list | [ansible.builtin.set_fact](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/set_fact_module.html) |
| Add primary IPs to local IPs list | [ansible.builtin.set_fact](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/set_fact_module.html) |
| Get all secondary MACs | [ansible.builtin.set_fact](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/set_fact_module.html) |
| Get secondary interface IPs | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |
| Add secondary IPs to local IPs list | [ansible.builtin.set_fact](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/set_fact_module.html) |
| Configure redirect script for host | template |
| Copy disable script | copy |
| Copy print script | copy |
| Copy sysctl conf | copy |
| Apply sysctl conf | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |
| Configure netplan for additional IPs | template |
| Apply netplan rules | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |
| Flush iptables rules | [ansible.builtin.command](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/command_module.html) |
| Process forwarding rules | [ansible.builtin.command](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/command_module.html) |
| Save and persist forwarding rules | [ansible.builtin.shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/shell_module.html) |
| reboot hosts | [ansible.builtin.reboot](https://docs.ansible.com/projects/ansible/latest/collections/ansible/builtin/reboot_module.html) |

### `run-windows-reg-file.yml`
**Required Variables:** `winrar_dest_dir, winrar_reg_file, winrar_dest_file`

| Task Name | Module |
|-----------|--------|
| make sure dest dir exists | [ansible.windows.win_file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_file_module.html) |
| copy reg file to host | [ansible.windows.win_copy](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_copy_module.html) |
| run winrar reg file on windows host | [ansible.windows.win_shell](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_shell_module.html) |
| cleanup and remove reg file from host | [ansible.windows.win_file](https://docs.ansible.com/projects/ansible/latest/collections/ansible/windows/win_file_module.html) |

## Notice

© 2026 MITRE. Approved for public release. Document number .

Licensed under the Apache License, Version 2.0 (the "License"); you may not use this
file except in compliance with the License. You may obtain a copy of the License at

<http://www.apache.org/licenses/LICENSE-2.0>

Unless required by applicable law or agreed to in writing, software distributed under
the License is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR CONDITIONS OF ANY
KIND, either express or implied. See the License for the specific language governing
permissions and limitations under the License.
