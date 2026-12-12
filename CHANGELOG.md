# Changelog

All notable changes to this project will be documented in this file.

## [1.0.0] - 2026-12-12

### Added
- Menu-driven C CLI Address Book supporting Create, Search, Edit, Delete, List, Save, and Exit operations.
- Input validation for unique 10-digit mobile numbers (`valid_phone`) and unique email addresses (`valid_email`).
- Persistent plain-text contact storage (`contacts.txt`) via `saveContactsToFile` and `loadContactsFromFile`.
- Cross-platform `makefile` supporting Windows (`mingw32-make`) and POSIX (`make`) builds with `-Wall -Wextra -std=c11`.
- Project documentation (`README.md`, `CONTRIBUTING.md`, `SECURITY.md`, `LICENSE`, `.gitignore`).

### Fixed
- Replaced non-portable GNU `strcasestr` with a standard C `case_insensitive_strstr` implementation in `contact.c`.
- Added cross-platform sleep handling (`Sleep` on Windows, `usleep` on POSIX) to eliminate deprecation warnings and support Windows/POSIX builds.
- Added missing include guard and `"contact.h"` include to `populate.h`.
- Added bounds checking for `MAX_CONTACTS`, contact indices in `editContact`/`deleteContact`, bounded `scanf` field widths, and missing `@` validation in `valid_email`.
- Added NULL file-pointer guard in `saveContactsToFile` and bounded `fscanf` loading in `loadContactsFromFile`.
- Removed stale precompiled `a.out` binary from the repository.
