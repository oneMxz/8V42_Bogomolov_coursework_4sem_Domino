#include "handwidget.h"
#include <QPainter>
#include <QMouseEvent>

HandWidget::HandWidget(QWidget *parent) : QWidget(parent) {}

void HandWidget::setHand(const std::vector<Tile>& hand)
{
    _hand = hand;
    update();
    updateGeometry();
}

void HandWidget::clear()
{
    _hand.clear();
    update();
    updateGeometry();
}

void HandWidget::drawDots(QPainter& painter, int value, const QRect& rect) const
{
    if (value == 0) return;
    painter.setBrush(Qt::black);
    int w = rect.width();
    int h = rect.height();
    int r = qMin(w, h) / 6;
    QList<QPointF> positions;
    switch (value) {
    case 1: positions = {{0.5, 0.5}}; break;
    case 2: positions = {{0.25, 0.25}, {0.75, 0.75}}; break;
    case 3: positions = {{0.25, 0.25}, {0.5, 0.5}, {0.75, 0.75}}; break;
    case 4: positions = {{0.25, 0.25}, {0.25, 0.75}, {0.75, 0.25}, {0.75, 0.75}}; break;
    case 5: positions = {{0.25, 0.25}, {0.25, 0.75}, {0.5, 0.5}, {0.75, 0.25}, {0.75, 0.75}}; break;
    case 6: positions = {{0.25, 0.25}, {0.25, 0.5}, {0.25, 0.75}, {0.75, 0.25}, {0.75, 0.5}, {0.75, 0.75}}; break;
    default: return;
    }
    for (const QPointF& p : positions) {
        int x = rect.x() + static_cast<int>(p.x() * rect.width());
        int y = rect.y() + static_cast<int>(p.y() * rect.height());
        painter.drawEllipse(QPoint(x, y), r, r);
    }
    painter.setBrush(Qt::white);
}

void HandWidget::paintEvent(QPaintEvent*)
{

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setBrush(Qt::white);
    painter.setPen(Qt::black);

    int x = margin();
    int y = (height() - tileHeight()) / 2;

    for (size_t i = 0; i < _hand.size(); ++i) {
        const Tile& tile = _hand[i];
        // Верхний квадрат (левое число)
        QRect topRect(x, y, tileWidth(), squareSize);
        painter.drawRect(topRect);
        // Нижний квадрат (правое число)
        QRect bottomRect(x, y + squareSize, tileWidth(), squareSize);
        painter.drawRect(bottomRect);
        // Разделительная линия горизонтальная
        painter.drawLine(x, y + squareSize, x + tileWidth(), y + squareSize);
        // Точки
        drawDots(painter, tile.getLeft(), topRect);
        drawDots(painter, tile.getRight(), bottomRect);

        // рисование костяшки (квадраты, линия, точки)
        if ((int)i == _selectedIndex) {
            painter.fillRect(x, y, tileWidth(), tileHeight(), QColor(255, 255, 0, 100));
        }

        x += tileWidth() + spacing;
    }
}

int HandWidget::indexAt(int x, int y) const
{
    int left = margin();
    int top = (height() - tileHeight()) / 2;
    int right = left + static_cast<int>(_hand.size()) * (tileWidth() + spacing);
    int bottom = top + tileHeight();
    if (x < left || x > right || y < top || y > bottom) return -1;
    int tileIndex = (x - left) / (tileWidth() + spacing);
    if (tileIndex < 0 || tileIndex >= (int)_hand.size()) return -1;
    return tileIndex;
}

void HandWidget::setSelectedIndex(int index)
{
    _selectedIndex = index;
    update();
}

void HandWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        int idx = indexAt(event->pos().x(), event->pos().y());
        if (idx >= 0) emit tileChosen(idx);
    }
}

QSize HandWidget::sizeHint() const
{
    int width = margin() + static_cast<int>(_hand.size()) * (tileWidth() + spacing) + margin();
    return QSize(width, tileHeight() + 2 * margin());
}