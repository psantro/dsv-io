# Code Style Guidelines

Write code that is **clear, resilient, maintainable, and easy to reason about**. Favor simplicity over cleverness, explicit intent over implicit behavior, and flat control flow over deeply nested structures.

Follow these principles:

## 1. Keep Code Flat — Be a Never Nester
- Avoid deeply nested conditionals, loops, callbacks, and exception-handling blocks.
- Keep the happy path at the lowest possible indentation level.
- Use early returns, guard clauses, and exceptions to handle invalid states and failure conditions before executing the main logic.
- Prefer handling exceptional cases first rather than wrapping the happy path in multiple conditional blocks.
- Limit nesting to **two indentation levels**. A third level is acceptable only when structurally unavoidable, never as a substitute for refactoring.
- Extract complex or deeply nested logic into well-named functions.

## 2. Use Meaningful Names
- Choose descriptive, intention-revealing names for variables, functions, classes, and modules.
- Avoid vague names, unnecessary abbreviations, and unexplained acronyms.
- Names should communicate purpose and behavior without requiring comments.
- Prefer self-documenting code over explanatory comments.

## 3. Extract and Organize Logic
- Keep functions focused on a single responsibility.
- Extract reusable or logically independent operations into dedicated functions.
- Keep functions small enough to understand at a glance.
- Avoid unnecessary abstractions: extraction should improve clarity, reuse, or testability.
- Separate business logic from infrastructure, side effects, and implementation details where appropriate.

## 4. Write Resilient Code
- Identify and validate potential failure points, including external inputs, dependencies, I/O operations, and unexpected states.
- Validate assumptions at system boundaries rather than scattering redundant checks throughout the code.
- Handle errors explicitly and intentionally. Never silently swallow exceptions or ignore failed operations.
- Fail fast when continuing would produce invalid or unpredictable results.
- Provide meaningful error messages that help identify the cause of failures.
- Do not assume that external systems, user input, or dependencies will behave as expected.

## 5. Keep Code DRY
- Follow the **Don't Repeat Yourself (DRY)** principle.
- Extract duplicated logic when doing so creates a clear, reusable abstraction.
- Centralize shared constants, configuration, and business rules.
- Avoid premature generalization: duplicated code is preferable to an abstraction that makes the code harder to understand.

## 6. Make Intent Explicit
- Extract magic numbers, strings, and other literals into named constants when the name adds meaningful context.
- Prefer explicit logic over clever shortcuts or unnecessarily compact expressions.
- Make side effects, dependencies, and return values easy to identify.
- Avoid hidden state and surprising behavior.
- Use comments to explain *why* something is done, not merely *what* the code does.

## 7. Prioritize Readability
- Optimize for the developer who will read and maintain the code, not for minimizing lines of code.
- Keep related operations together and separate unrelated concerns.
- Use consistent formatting and follow the conventions of the language and project.
- Break long expressions into meaningful intermediate variables when doing so improves comprehension.
- Never sacrifice clarity just to satisfy a formatting or line-length constraint.

## Core Rule

**Be a never nester. Be explicit. Be defensive. Be DRY.**

When choosing between a clever, compact implementation and a straightforward, readable one, always favor the straightforward implementation.

Before considering a task complete, review the code for unnecessary nesting, unclear naming, duplicated logic, unhandled failure cases, and avoidable complexity.
