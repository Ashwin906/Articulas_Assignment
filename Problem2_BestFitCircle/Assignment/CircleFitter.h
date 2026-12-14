#ifndef CircleFitter_h
#define CircleFitter_h

#include "GridModel.h"
#include <vector>
#include <cmath>
#include <string>

struct CircleFitResult
{
    bool valid = false;
    Point2D center = { 0.0f, 0.0f };
    float radius = 0.0f;
    std::string errorMessage;
};

class CircleFitter
{
public:
    static CircleFitResult fit(const std::vector<Point2D>& points)
    {
        CircleFitResult result;

        if (points.size() < 3) {
            result.errorMessage = "Select at least 3 points to fit a circle.";
            return result;
        }

        // Solve x^2 + y^2 + A*x + B*y + C = 0 in least-squares sense
        // Normal equations: M * [A, B, C]^T = rhs
        double sX = 0.0, sY = 0.0;
        double sXX = 0.0, sYY = 0.0, sXY = 0.0;
        double sXXX = 0.0, sYYY = 0.0, sXXY = 0.0, sXYY = 0.0;
        const double n = static_cast<double>(points.size());

        for (const auto& p : points) {
            double x = static_cast<double>(p.x);
            double y = static_cast<double>(p.y);
            double xx = x * x;
            double yy = y * y;

            sX += x;
            sY += y;
            sXX += xx;
            sYY += yy;
            sXY += x * y;
            sXXX += xx * x;
            sYYY += yy * y;
            sXXY += xx * y;
            sXYY += x * yy;
        }

        double mat[3][4] = {
            { sXX, sXY, sX, -(sXXX + sXYY) },
            { sXY, sYY, sY, -(sXXY + sYYY) },
            { sX,  sY,  n,  -(sXX + sYY) }
        };

        // Gaussian elimination with partial pivoting
        const double eps = 1e-9;
        for (int col = 0; col < 3; ++col) {
            int pivotRow = col;
            double maxVal = std::fabs(mat[col][col]);
            for (int r = col + 1; r < 3; ++r) {
                double val = std::fabs(mat[r][col]);
                if (val > maxVal) {
                    maxVal = val;
                    pivotRow = r;
                }
            }

            if (maxVal < eps) {
                result.errorMessage = "Points are collinear or degenerate; cannot fit a circle.";
                return result;
            }

            if (pivotRow != col) {
                for (int k = col; k < 4; ++k) {
                    std::swap(mat[col][k], mat[pivotRow][k]);
                }
            }

            for (int r = col + 1; r < 3; ++r) {
                double factor = mat[r][col] / mat[col][col];
                for (int k = col; k < 4; ++k) {
                    mat[r][k] -= factor * mat[col][k];
                }
            }
        }

        // Back substitution
        double sol[3] = { 0.0, 0.0, 0.0 };
        for (int r = 2; r >= 0; --r) {
            double sum = mat[r][3];
            for (int k = r + 1; k < 3; ++k) {
                sum -= mat[r][k] * sol[k];
            }
            sol[r] = sum / mat[r][r];
        }

        double A = sol[0];
        double B = sol[1];
        double C = sol[2];

        double cx = -A / 2.0;
        double cy = -B / 2.0;
        double rSq = (A * A + B * B) / 4.0 - C;

        if (rSq <= eps || !std::isfinite(rSq) || !std::isfinite(cx) || !std::isfinite(cy)) {
            result.errorMessage = "Computed circle is invalid.";
            return result;
        }

        result.valid = true;
        result.center = { static_cast<float>(cx), static_cast<float>(cy) };
        result.radius = static_cast<float>(std::sqrt(rSq));
        return result;
    }
};

#endif // CircleFitter_h