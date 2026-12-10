# Employee Payroll Management System (C)

A menu-driven Employee Payroll Management System written in C, featuring high-precision integer-cents financial calculations, formatted payslip generation, department-wise payroll reporting, and persistent file storage.

## Features
- **Employee Management:** Add new employees with duplicate ID checks and strict input validation, or update existing base salaries.
- **High-Precision Calculation Engine:** Uses 64-bit integers (`long long`) to compute all monetary values in cents with `llround()`, avoiding IEEE-754 floating-point rounding drift.
- **Deductions & Guardrails:** Automatically calculates Income Tax and Provident Fund (`5.0%`), with an over-deduction guard so Net Pay never drops below `0.00`.
- **Formatted Payslips:** Generates clean, right-aligned individual payslips.
- **Department-wise Reports:** Case-insensitive department filtering with a full summary footer (`TOTAL` base salary, tax, and net pay).
- **Persistent File I/O:** Automatically loads from and saves records to `payroll.dat` using a pipe-delimited (`|`) format to support multi-word names and departments.

## How to Compile & Run

### Using GCC (Linux / macOS / MinGW on Windows)
```bash
gcc payroll.c -o payroll -lm
./payroll
