/**
 *  y = mx + b (and standard form ax + by = c).
 *
 */

 #pragma once

#include <cmath>
#include <optional>

namespace hft_math {

// Hot-path 1D linear model: y = m * x + b.
// Precompute `m` and `b` when parameters change so `predict(x)` is a single FMA.
class LinearModel1D {
public:
    constexpr LinearModel1D() noexcept = default;

    constexpr LinearModel1D(double slope, double intercept) noexcept
        : m_(slope), b_(intercept) {}

    // Builds y = (num / denom) * x + intercept using a reciprocal computed once
    // during parameter setup rather than on every hot-path call.
    [[nodiscard]] static std::optional<LinearModel1D> from_ratio(
        double num,
        double denom,
        double intercept = 0.0,
        double min_abs_denom = 1e-12) noexcept {
        if (!std::isfinite(num) || !std::isfinite(denom) ||
            !std::isfinite(intercept) || !std::isfinite(min_abs_denom) ||
            min_abs_denom < 0.0) {
            return std::nullopt;
        }
        if (std::abs(denom) <= min_abs_denom) {
            return std::nullopt;
        }
        const double inv_denom = 1.0 / denom;
        const double slope = num * inv_denom;
        if (!std::isfinite(slope)) {
            return std::nullopt;
        }
        return LinearModel1D{slope, intercept};
    }

    // Converts standard form a * x + b * y = c into slope-intercept form:
    // y = (-a / b) * x + (c / b), when |b| > min_abs_b.
    [[nodiscard]] static std::optional<LinearModel1D> from_standard_form(
        double a,
        double b,
        double c,
        double min_abs_b = 1e-12) noexcept {
        if (!std::isfinite(a) || !std::isfinite(b) || !std::isfinite(c) ||
            !std::isfinite(min_abs_b) || min_abs_b < 0.0) {
            return std::nullopt;
        }
        if (std::abs(b) <= min_abs_b) {
            return std::nullopt;
        }
        const double inv_b = 1.0 / b;
        const double slope = (-a) * inv_b;
        const double intercept = c * inv_b;
        if (!std::isfinite(slope) || !std::isfinite(intercept)) {
            return std::nullopt;
        }
        return LinearModel1D{slope, intercept};
    }

    // Evaluates y = m * x + b with a single fused multiply-add.
    [[nodiscard]] inline double predict(double x) const noexcept {
        return std::fma(m_, x, b_);
    }

    // Solves y = m * x + b for x: x = (y - b) / m.
    [[nodiscard]] std::optional<double> solve_x(
        double y, double min_abs_slope = 1e-12) const noexcept {
        if (!std::isfinite(y) || !std::isfinite(m_) || !std::isfinite(b_) ||
            !std::isfinite(min_abs_slope) || min_abs_slope < 0.0 ||
            std::abs(m_) <= min_abs_slope) {
            return std::nullopt;
        }
        const double inv_m = 1.0 / m_;
        const double x = (y - b_) * inv_m;
        if (!std::isfinite(x)) {
            return std::nullopt;
        }
        return x;
    }

    [[nodiscard]] constexpr double slope() const noexcept { return m_; }
    [[nodiscard]] constexpr double intercept() const noexcept { return b_; }

private:
    double m_ = 0.0;
    double b_ = 0.0;
};

// Micro-price linear in order-book imbalance x:
// fair_value = mid + (0.5 * spread) * x.
[[nodiscard]] inline std::optional<LinearModel1D> make_imbalance_microprice(
    double mid, double spread, double min_spread = 0.0) noexcept {
    if (!std::isfinite(mid) || !std::isfinite(spread) ||
        !std::isfinite(min_spread) || spread < min_spread) {
        return std::nullopt;
    }
    const double half_spread = 0.5 * spread;
    if (!std::isfinite(half_spread)) {
        return std::nullopt;
    }
    return LinearModel1D{half_spread, mid};
}

}  // namespace hft_math