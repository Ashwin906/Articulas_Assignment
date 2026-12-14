#ifndef CircleRasterizer_h
#define CircleRasterizer_h

#include "GridModel.h"
#include <cmath>
#include <limits>

struct RasterizeResult
{
    bool hasSelection = false;
    float innerRadius = 0.0f;
    float outerRadius = 0.0f;
};

class CircleRasterizer
{
public:
    static RasterizeResult rasterize(GridModel& grid, Point2D center, float radius)
    {
        grid.clearSelection();
        RasterizeResult result;

        if (radius <= 0.0f) {
            return result;
        }

        float minDist = std::numeric_limits<float>::max();
        float maxDist = 0.0f;

        // MVP tolerance: half a logical grid unit from the ideal circumference
        const float tolerance = 0.5f;

        for (int r = 0; r < GridModel::GRID_SIZE; ++r) {
            for (int c = 0; c < GridModel::GRID_SIZE; ++c) {
                float dx = static_cast<float>(c) - center.x;
                float dy = static_cast<float>(r) - center.y;
                float dist = std::sqrt(dx * dx + dy * dy);

                if (std::fabs(dist - radius) <= tolerance) {
                    grid.setSelected(r, c, true);
                    if (dist < minDist) minDist = dist;
                    if (dist > maxDist) maxDist = dist;
                    result.hasSelection = true;
                }
            }
        }

        if (result.hasSelection) {
            result.innerRadius = minDist;
            result.outerRadius = maxDist;
        }

        return result;
    }
};

#endif // CircleRasterizer_h