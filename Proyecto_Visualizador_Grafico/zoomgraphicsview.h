#ifndef ZOOMGRAPHICSVIEW_H
#define ZOOMGRAPHICSVIEW_H

#include <QGraphicsView>
#include <QWheelEvent>

class ZoomGraphicsView : public QGraphicsView
{
    Q_OBJECT
public:
    explicit ZoomGraphicsView(QWidget* parent = nullptr) : QGraphicsView(parent) {}

protected:
    void wheelEvent(QWheelEvent* event) override {
        const double scaleFactor = 1.15;

        if (event->angleDelta().y() > 0) {
            scale(scaleFactor, scaleFactor);
        } else {
            scale(1.0 / scaleFactor, 1.0 / scaleFactor);
        }
    }
};

#endif // ZOOMGRAPHICSVIEW_H
