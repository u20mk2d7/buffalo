# Algebra: Elementary to Advanced - Equations & Inequalities: https://www.coursera.org/learn/algebra-i/home/welcome

Algebra: Elementary to Advanced — Equations & Inequalities

Course: Algebra: Elementary to Advanced — Equations & Inequalities

Overview

This learning roadmap connects fundamental algebra concepts to practical, performance-oriented C++ development.

Each module translates mathematical concepts into reusable C++ headers, focusing on numerical precision, financial calculations, risk management, and efficient mathematical computation.

The goal is to build a small, reliable mathematical foundation that can be reused in trading systems and other performance-critical applications.

Learning Modules
Module 1 — The Structure of Numbers

Implementation: tick_math.hpp

Focus: Numeric representation, precision, and safe integer arithmetic.

Key concepts:

Understand the differences between integers and real numbers.
Explore floating-point representation and rounding modes.
Implement safe conversions between prices, ticks, quantities, and lots.
Use int64_t and __int128 for overflow-safe integer multiplication.
Handle boundary conditions and prevent arithmetic overflow.

Practical application: Reliable price-to-tick and quantity-to-lot conversions in financial systems.

Module 2 — Linear Equations

Implementation: linear_model.hpp

Focus: Linear models and efficient numerical evaluation.

Key concepts:

Understand slope-intercept form: .
Implement reusable linear models.
Precompute slopes, intercepts, and reciprocals when appropriate.
Use std::fma (fused multiply-add) to improve numerical accuracy and reduce computation overhead.
Evaluate signals, microprices, and fee models efficiently.

Practical application: Fast linear calculations for trading signals, microprice estimation, and fee evaluation.

Module 3 — Solving Inequalities

Implementation: risk_bounds.hpp

Focus: Constraints, intervals, and risk validation.

Key concepts:

Represent valid ranges using half-open intervals: .
Implement clamping and range validation.
Evaluate risk, position-size, and notional constraints.
Handle boundary conditions explicitly.
Reject NaN and non-finite values to prevent invalid calculations.

Practical application: Enforce trading limits and validate orders before execution.

Module 4 — Systems of Equations

Implementation: linear_system_2x2.hpp

Focus: Solving small systems of linear equations efficiently.

Key concepts:

Understand two-variable linear systems.
Implement stack-allocated linear system solvers.
Calculate solutions using determinants.
Detect singular and near-singular systems.
Handle numerical edge cases and invalid inputs.

Practical application: Solve two-leg hedge ratios and other two-variable financial models.

Module 5 — Final Exam: Integration & Testing

Implementation: Combined test suite

Focus: Verify that all four mathematical components work together reliably.

Key objectives:

Build an integrated test suite covering all four headers.
Test normal operating conditions and numerical boundaries.
Verify rounding, overflow, and precision behavior.
Test interval boundaries and invalid numerical inputs.
Validate singular and near-sing


