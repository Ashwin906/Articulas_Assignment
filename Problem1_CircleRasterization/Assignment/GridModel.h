#ifndef GridModel_h
#define GridModel_h

#include <array>
#include <algorithm>
#include <cmath>

struct Point2D
{
    float x;
    float y;
};

class GridModel
{
public:
    static const int GRID_SIZE = 20;

    GridModel()
    {
        clearSelection();
    }

    void clearSelection()
    {
        for (int r = 0; r < GRID_SIZE; ++r) {
            for (int c = 0; c < GRID_SIZE; ++c) {
                _selected[r][c] = false;
            }
        }
    }

    bool isSelected(int row, int col) const
    {
        return _selected[row][col];
    }

    void setSelected(int row, int col, bool selected)
    {
        if (row >= 0 && row < GRID_SIZE && col >= 0 && col < GRID_SIZE) {
            _selected[row][col] = selected;
        }
    }

    void toggleSelected(int row, int col)
    {
        if (row >= 0 && row < GRID_SIZE && col >= 0 && col < GRID_SIZE) {
            _selected[row][col] = !_selected[row][col];
        }
    }

    float getSpacing(int canvasWidth, int canvasHeight) const
    {
        float minDim = static_cast<float>(std::min(canvasWidth, canvasHeight));
        float margin = minDim * 0.08f;
        return (minDim - 2.0f * margin) / (GRID_SIZE - 1);
    }

    Point2D getOrigin(int canvasWidth, int canvasHeight) const
    {
        float spacing = getSpacing(canvasWidth, canvasHeight);
        float gridSpan = spacing * (GRID_SIZE - 1);
        return {
            (canvasWidth - gridSpan) * 0.5f,
            (canvasHeight - gridSpan) * 0.5f
        };
    }

    Point2D gridToCanvas(float gx, float gy, int canvasWidth, int canvasHeight) const
    {
        float spacing = getSpacing(canvasWidth, canvasHeight);
        Point2D origin = getOrigin(canvasWidth, canvasHeight);
        return {
            origin.x + gx * spacing,
            origin.y + gy * spacing
        };
    }

    Point2D canvasToGrid(float px, float py, int canvasWidth, int canvasHeight) const
    {
        float spacing = getSpacing(canvasWidth, canvasHeight);
        Point2D origin = getOrigin(canvasWidth, canvasHeight);
        return {
            (px - origin.x) / spacing,
            (py - origin.y) / spacing
        };
    }

    bool findNearestPoint(int px, int py, int canvasWidth, int canvasHeight,
        int& outRow, int& outCol) const
    {
        Point2D g = canvasToGrid(static_cast<float>(px), static_cast<float>(py),
            canvasWidth, canvasHeight);
        int col = static_cast<int>(std::round(g.x));
        int row = static_cast<int>(std::round(g.y));

        if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE) {
            return false;
        }

        float dx = g.x - col;
        float dy = g.y - row;
        float distSq = dx * dx + dy * dy;

        if (distSq <= 0.35f * 0.35f) {
            outRow = row;
            outCol = col;
            return true;
        }
        return false;
    }

private:
    std::array<std::array<bool, GRID_SIZE>, GRID_SIZE> _selected;
};

#endif