#include "boardwidget.h"
#include <QPainter>

BoardWidget::BoardWidget(QWidget *parent) : QWidget(parent) {}

void BoardWidget::setBoard(const std::vector<Tile>& chain)
{
    _chain = chain;
    update();
    updateGeometry();
}

QSize BoardWidget::sizeHint() const
{
    int width = static_cast<int>(_chain.size()) * (2 * squareSize + spacing);
    if (width < 0) width = 0;
    return QSize(width, squareSize);
}


void BoardWidget::drawDots(QPainter& painter, int value, const QRect& rect) const
{
    if (value == 0) return;
    painter.setBrush(Qt::black);
    int w = rect.width();
    int h = rect.height();
    int r = qMin(w, h) / 7; // радиус точек (чуть меньше)
    // Координаты для стандартного расположения точек на домино
    QList<QPointF> positions;
    switch (value) {
    case 1: positions = {{0.5, 0.5}}; break;
    case 2: positions = {{0.25, 0.25}, {0.75, 0.75}}; break;
    case 3: positions = {{0.25, 0.25}, {0.5, 0.5}, {0.75, 0.75}}; break;
    case 4: positions = {{0.25, 0.25}, {0.25, 0.75}, {0.75, 0.25}, {0.75, 0.75}}; break;
    case 5: positions = {{0.25, 0.25}, {0.25, 0.75}, {0.5, 0.5}, {0.75, 0.25}, {0.75, 0.75}}; break;
    case 6: positions = {{0.25, 0.25}, {0.25, 0.5}, {0.25, 0.75}, {0.75, 0.25}, {0.75, 0.5}, {0.75, 0.75}}; break;
    }
    for (const QPointF& p : positions) {
        int x = rect.x() + static_cast<int>(p.x() * rect.width());
        int y = rect.y() + static_cast<int>(p.y() * rect.height());
        painter.drawEllipse(QPoint(x, y), r, r);
    }
    painter.setBrush(Qt::white); // восстанавливаем кисть (если нужно)
}

void BoardWidget::paintEvent(QPaintEvent*)
{
    qDebug() << "BoardWidget::paintEvent, chain size:" << _chain.size();

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(Qt::white);
    painter.setPen(Qt::black);

    int x = 0;
    int y = (height() - squareSize) / 2;

    for (size_t i = 0; i < _chain.size(); ++i) {
        const Tile& tile = _chain[i];
        // Рисуем левый квадрат
        QRect leftRect(x, y, squareSize, squareSize);
        painter.drawRect(leftRect);
        // Рисуем правый квадрат
        QRect rightRect(x + squareSize, y, squareSize, squareSize);
        painter.drawRect(rightRect);
        // Разделительная линия между квадратами (опционально)
        painter.drawLine(x + squareSize, y, x + squareSize, y + squareSize);
        // Точки
        drawDots(painter, tile.getLeft(), leftRect);
        drawDots(painter, tile.getRight(), rightRect);
        // Сдвигаемся на ширину костяшки + отступ
        x += 2 * squareSize + spacing;
    }
}