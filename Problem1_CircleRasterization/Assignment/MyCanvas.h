#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include "GridModel.h"
#include "CircleRasterizer.h"

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    GridModel _grid;
    bool _isDragging;
    bool _hasResult;
    Point2D _centerGrid;
    float _radiusGrid;
    RasterizeResult _result;
};

#endif // MyCanvas_h