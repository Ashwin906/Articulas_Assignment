#include "MyCanvas.h"
#include <cmath>

MyCanvas::MyCanvas()
    : _isDragging(false)
    , _hasResult(false)
    , _centerGrid{ 0.0f, 0.0f }
    , _radiusGrid(0.0f)
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();

    // 1. Draw the 20x20 grid
    for (int r = 0; r < GridModel::GRID_SIZE; ++r) {
        for (int c = 0; c < GridModel::GRID_SIZE; ++c) {
            Point2D pos = _grid.gridToCanvas(static_cast<float>(c),
                                             static_cast<float>(r),
                                             _width, _height);
            if (_grid.isSelected(r, c)) {
                drawPoint(static_cast<GLint>(std::round(pos.x)),
                          static_cast<GLint>(std::round(pos.y)),
                          0, 100, 255); // Blue
            } else {
                drawPoint(static_cast<GLint>(std::round(pos.x)),
                          static_cast<GLint>(std::round(pos.y)),
                          160, 160, 160); // Gray
            }
        }
    }

    float spacing = _grid.getSpacing(_width, _height);
    Point2D centerPx = _grid.gridToCanvas(_centerGrid.x, _centerGrid.y, _width, _height);

    if (_isDragging && _radiusGrid > 0.0f) {
        drawCircle(centerPx.x, centerPx.y, _radiusGrid * spacing, 0, 100, 255, 1.5f);
    }

    if (_hasResult && _radiusGrid > 0.0f) {
        drawCircle(centerPx.x, centerPx.y, _radiusGrid * spacing, 0, 100, 255, 3.0f);

        if (_result.hasSelection) {
            drawCircle(centerPx.x, centerPx.y, _result.innerRadius * spacing, 220, 30, 30, 1.0f);
            drawCircle(centerPx.x, centerPx.y, _result.outerRadius * spacing, 220, 30, 30, 1.0f);
        }
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON) {
        return;
    }

    Point2D mouseGrid = _grid.canvasToGrid(static_cast<float>(x), static_cast<float>(y),
                                           _width, _height);

    if (state == GLUT_DOWN) {
        _grid.clearSelection();
        _hasResult = false;
        _isDragging = true;
        _centerGrid = mouseGrid;
        _radiusGrid = 0.0f;
    } else if (state == GLUT_UP && _isDragging) {
        _isDragging = false;
        float dx = mouseGrid.x - _centerGrid.x;
        float dy = mouseGrid.y - _centerGrid.y;
        _radiusGrid = std::sqrt(dx * dx + dy * dy);
        _result = CircleRasterizer::rasterize(_grid, _centerGrid, _radiusGrid);
        _hasResult = true;
    }

    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (!_isDragging) {
        return;
    }

    Point2D mouseGrid = _grid.canvasToGrid(static_cast<float>(x), static_cast<float>(y),
                                           _width, _height);
    float dx = mouseGrid.x - _centerGrid.x;
    float dy = mouseGrid.y - _centerGrid.y;
    _radiusGrid = std::sqrt(dx * dx + dy * dy);

    refresh();
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    if (key == 27) { 
        exit(0);
    }
    refresh();
}