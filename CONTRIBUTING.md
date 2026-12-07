# Contributing to Zrud Code

Thank you for your interest in contributing to Zrud Code! We welcome contributions from developers of all experience levels.

## 🎯 How to Contribute

### 1. Good First Issues
Look for issues labeled `good first issue` — these are beginner-friendly tasks that help you get familiar with the codebase.

### 2. Development Workflow

```bash
# Fork the repository
git clone https://github.com/rhdevid/zrud-code.git
cd zrud-code

# Create a feature branch
git checkout -b feature/your-feature-name

# Make your changes
# ...

# Commit your changes (one file per commit preferred)
git add <file>
git commit -m "type: description"

# Push and open a Pull Request
git push origin feature/your-feature-name
```

### 3. Commit Message Convention

We follow [Conventional Commits](https://www.conventionalcommits.org/):

| Type | Description |
|------|-------------|
| `feat` | New feature |
| `fix` | Bug fix |
| `docs` | Documentation changes |
| `style` | Formatting, no code change |
| `refactor` | Code refactoring |
| `test` | Adding or fixing tests |
| `chore` | Build/CI changes |

Example: `feat: add async/await support to parser`

### 4. Pull Request Process

1. Open a PR against `main`
2. Ensure CI passes on all 3 OS (Linux, Windows, macOS)
3. Request review from a core maintainer
4. Address review feedback
5. Maintainer merges after approval

### 5. Code Style

- Use 4 spaces for indentation (no tabs)
- Max line length: 100 characters
- Follow the naming conventions in `SPEC.md`
- Run `zrud fmt` before submitting

### 6. Reporting Bugs

Use the bug report template in `.github/ISSUE_TEMPLATE/`. Include:
- Zrud Code version
- OS and architecture
- Minimal reproducible example
- Expected vs actual behavior

---

## 📄 License

By contributing, you agree that your contributions will be licensed under the MIT License.

---

Created by RHDev
