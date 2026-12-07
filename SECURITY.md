# Security Policy

## Supported Versions

| Version | Supported |
|---------|-----------|
| 1.0.x   | ✅ Yes    |
| < 1.0   | ❌ No     |

## Reporting a Vulnerability

We take security seriously. If you discover a security vulnerability in Zrud Code, please report it responsibly.

### How to Report

1. **Do not** open a public GitHub issue for security vulnerabilities
2. Email the security team at: security@zrud.dev
3. Include the following details:
   - Description of the vulnerability
   - Steps to reproduce
   - Affected versions
   - Potential impact
   - Suggested fix (if any)

### What to Expect

- We will acknowledge your report within 48 hours
- We will provide a status update within 7 days
- We will work with you to develop and test a fix
- We will credit you in the security advisory (unless you prefer anonymity)

## Scope

This policy covers:
- The Zrud Code compiler (`zrudc`)
- The standard library (`std`)
- The `zrud` CLI tool
- The language server (`zrud-lsp`)

## Memory Safety

Zrud Code is designed for systems programming without garbage collection. Developers are responsible for:
- Proper memory management when using raw pointers (`*u8`, `*void`)
- Safe use of `@syscall(...)` and `@emit_bytes(...)`
- Avoiding use-after-free and buffer overflows in `unsafe` blocks

---

Created by RHDev
