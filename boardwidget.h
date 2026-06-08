#ifndef BOARDWIDGET_H
#define BOARDWIDGET_H

#include <QWidget>
#include <vector>
#include "Tile.h"

class BoardWidget : public QWidget
{
    Q_OBJECT
public:
    explicit BoardWidget(QWidget *parent = nullptr);
    void setBoard(const std::vector<Tile>& chain);
    QSize sizeHint() const override;
protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void drawDots(QPainter& painter, int value, const QRect& rect) const;
    std::vector<Tile> _chain;
    static constexpr int squareSize = 50; // размер одного квадрата
    static constexpr int spacing = 5;
};

#endif