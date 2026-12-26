#ifndef STRUCTURE_GRAPHICS_H
#define STRUCTURE_GRAPHICS_H

#include "BaseSequences/DynamicArray.hpp"
#include <QFontMetrics>
#include <QGraphicsEllipseItem>
#include <QGraphicsScene>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsView>
#include <QPainter>
#include <QPolygonF>
#include <QResizeEvent>
#include <QScrollBar>

class StructureGraphicsView : public QGraphicsView {
public:
    /* Создаёт белую область с отдельной сценой */
    explicit StructureGraphicsView(QWidget* parent) : QGraphicsView(parent) {
        setScene(new QGraphicsScene(this));
        setRenderHint(QPainter::Antialiasing);
        setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        setBackgroundBrush(Qt::white);
    }

    /* Вписывает схему в панель без увеличения небольших схем */
    void fitScene() {
        resetTransform();
        fitInView(sceneRect(), Qt::KeepAspectRatio);
        if(transform().m11() > 1) resetTransform();
    }

protected:
    /* Обновляет масштаб при изменении размера панели */
    void resizeEvent(QResizeEvent* event) override {
        QGraphicsView::resizeEvent(event);
        fitScene();
    }
};

/* Выводит порядок обхода в виде последовательности вершин со стрелками */
inline void drawTraversalSequence(QGraphicsView& view, const DynamicArray<QString>& values,
                                  const QFont& font, const QString& emptyMessage = {}) {
    QGraphicsScene* scene = view.scene();
    scene->clear();
    const QFontMetrics metrics(font);
    double radius = 30;
    for(int i = 0; i < values.GetLength(); ++i) {
        radius = qMax(radius, (metrics.horizontalAdvance(values[i]) + 20) / 2.0);
    }
    if(values.GetLength() == 0) scene->addSimpleText(emptyMessage);
    for(int i = 0; i < values.GetLength(); ++i) {
        const double x = radius + i * (2 * radius + 48);
        QGraphicsEllipseItem* circle = scene->addEllipse(-radius, -radius, 2 * radius, 2 * radius,
            QPen(QColor(45, 65, 95), 2), QBrush(QColor(225, 237, 255)));
        circle->setPos(x, 0);
        circle->setData(0, values[i]);
        QGraphicsSimpleTextItem* text = scene->addSimpleText(values[i], font);
        text->setPos(x - text->boundingRect().width() / 2, -text->boundingRect().height() / 2);
        if(i + 1 < values.GetLength()) {
            const double end = x + radius + 48;
            const QColor color(90, 100, 115);
            scene->addLine(x + radius, 0, end - 8, 0, QPen(color, 2));
            QPolygonF arrow;
            arrow << QPointF(end, 0) << QPointF(end - 8, -5) << QPointF(end - 8, 5);
            scene->addPolygon(arrow, QPen(color), QBrush(color));
        }
    }
    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-16, -16, 16, 16));
    view.show();
    view.horizontalScrollBar()->setValue(view.horizontalScrollBar()->minimum());
}

#endif /* STRUCTURE_GRAPHICS_H */
