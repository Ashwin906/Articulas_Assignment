#include "MyCanvas.h"
#include <iostream>
#include <vector>
#include <cmath>

MyCanvas::MyCanvas()
{
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::display()
{
    clear();

    // 1. Draw 20x20 grid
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

    // 2. Draw best-fit circle if valid
    if (_fitResult.valid) {
        float spacing = _grid.getSpacing(_width, _height);
        Point2D centerPx = _grid.gridToCanvas(_fitResult.center.x, _fitResult.center.y,
                                              _width, _height);
        drawCircle(centerPx.x, centerPx.y, _fitResult.radius * spacing, 220, 30, 30, 2.0f);
    }

    swapBuffers();
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        int row = -1, col = -1;
        if (_grid.findNearestPoint(x, y, _width, _height, row, col)) {
            _grid.toggleSelected(row, col);
        }
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int x, int y)
{
    switch (key) {
    case 'g':
    case 'G': {
        std::vector<Point2D> selected;
        for (int r = 0; r < GridModel::GRID_SIZE; ++r) {
            for (int c = 0; c < GridModel::GRID_SIZE; ++c) {
                if (_grid.isSelected(r, c)) {
                    selected.push_back({ static_cast<float>(c), static_cast<float>(r) });
                }
            }
        }
        _fitResult = CircleFitter::fit(selected);
        if (!_fitResult.valid) {
            std::cout << _fitResult.errorMessage << std::endl;
        }
        break;
    }
    case 'c':
    case 'C':
        _grid.clearSelection();
        _fitResult = CircleFitResult();
        break;
    case 27: // ESC
        exit(0);
        break;
    default:
        break;
    }
    refresh();
}