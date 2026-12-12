# Contributing to Address Book (C CLI)

Thank you for your interest in contributing to this project.

## Development Workflow

1. Fork the repository and create a feature branch from `main`:
   ```bash
   git checkout -b feat/your-feature-name
   ```
2. Make focused, clean changes following the existing C11 codebase conventions.
3. Build with strict compiler warnings enabled and confirm zero warnings:
   - Windows (MinGW): `mingw32-make clean && mingw32-make`
   - Linux / macOS: `make clean && make`
4. Test all affected menu operations (Create, Search, Edit, Delete, List, Save, Exit).
5. Do not commit compiled binaries (`*.o`, `*.exe`, `*.out`, `addressbook`) or sensitive personal data.
6. Use clear [Conventional Commits](https://www.conventionalcommits.org/) messages (e.g., `feat:`, `fix:`, `docs:`, `refactor:`) when opening a pull request.
