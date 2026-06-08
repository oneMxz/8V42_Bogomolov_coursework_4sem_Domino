#ifndef HANDWIDGET_H
#define HANDWIDGET_H

#include <QWidget>
#include <vector>
#include "Tile.h"

class HandWidget : public QWidget
{
    Q_OBJECT
public:
    explicit HandWidget(QWidget *parent = nullptr);
    void setHand(const std::vector<Tile>& hand);
    void clear();
    void setSelectedIndex(int index);
    QSize sizeHint() const override;

signals:
    void tileChosen(int index);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private:
    void drawDots(QPainter& painter, int value, const QRect& rect) const;
    int indexAt(int x, int y) const;
    int _selectedIndex = -1;  // индекс выбранной костяшки, -1 если ничего не выбрано
    std::vector<Tile> _hand;
    static constexpr int squareSize = 40;   // размер половины костяшки
    static constexpr int spacing = 5;       // отступ между костяшками
    int margin() const { return 10; }
    int tileWidth() const { return squareSize; }
    int tileHeight() const { return 2 * squareSize; }
};

#endif