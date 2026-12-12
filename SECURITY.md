# Security Policy

## Supported Versions

The latest commit on the `main` branch is actively maintained.

## Scope & Data Handling

This application is an offline, local command-line C program that stores contact entries in a local plain-text file (`contacts.txt`). It does not expose network endpoints, use authentication tokens, or connect to external services.

- Do not commit real personal contact lists or sensitive data in `contacts.txt` when submitting pull requests.
- Input buffers use bounded `scanf`/`fscanf` widths and array index checks to prevent buffer overflows and out-of-bounds access.

## Reporting a Vulnerability

If you discover a memory safety issue, buffer overflow, or other security bug, please open a private security advisory on GitHub rather than disclosing exploit details in a public issue.
