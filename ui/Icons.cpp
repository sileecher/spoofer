#include "Icons.h"
#include <QPainter>
#include <QPainterPath>

namespace ui {
QIcon icon(Symbol symbol, QColor ink, int size) {
    QPixmap image(size * 3, size * 3);
    image.fill(Qt::transparent);
    QPainter p(&image);
    p.setRenderHint(QPainter::Antialiasing);
    p.scale(image.width() / 24.0, image.height() / 24.0);
    p.setPen(QPen(ink, 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    auto rect = [&](int x, int y, int width, int height, int r) {
        p.drawRoundedRect(QRectF(x, y, width, height), r, r);
    };
    auto check = [&] {
        p.drawPolyline(QPolygonF{{7.5, 12}, {10.5, 15}, {16.5, 9}});
    };
    QPainterPath path;
    switch (symbol) {
    case Symbol::Chip:
        rect(5, 5, 14, 14, 3);
        rect(9, 9, 6, 6, 1);
        for (int i : {8, 12, 16}) {
            p.drawLine(i, 2, i, 5);
            p.drawLine(i, 19, i, 22);
            p.drawLine(2, i, 5, i);
            p.drawLine(19, i, 22, i);
        }
        break;
    case Symbol::Windows:
        p.setPen(Qt::NoPen);
        p.setBrush(ink);
        for (int x : {3, 13})
            for (int y : {3, 13}) rect(x, y, 8, 8, 1);
        break;
    case Symbol::Board:
        rect(3, 3, 18, 18, 3);
        rect(7, 7, 6, 6, 1);
        p.drawLine(17, 7, 17, 13);
        p.drawLine(7, 17, 17, 17);
        break;
    case Symbol::Drive:
        rect(2, 12, 20, 8, 2);
        p.drawPolyline(QPolygonF{{2.5, 13}, {6, 5}, {18, 5}, {21.5, 13}});
        p.drawPoint(6, 16);
        p.drawPoint(10, 16);
        break;
    case Symbol::Shield:
        path.moveTo(12, 2);
        path.lineTo(20, 5.5);
        path.cubicTo(20.5, 14, 19, 18, 12, 22);
        path.cubicTo(5, 18, 3.5, 14, 4, 5.5);
        path.closeSubpath();
        p.drawPath(path);
        check();
        break;
    case Symbol::Copy:
        rect(8, 8, 13, 13, 2);
        path.moveTo(4, 16);
        path.quadTo(3, 16, 3, 14);
        path.lineTo(3, 5);
        path.quadTo(3, 3, 5, 3);
        path.lineTo(14, 3);
        path.quadTo(16, 3, 16, 4);
        p.drawPath(path);
        break;
    case Symbol::Refresh:
        p.drawArc(QRectF(4, 4, 16, 16), 60 * 16, 284 * 16);
        p.drawPolyline(QPolygonF{{20, 3}, {20, 9}, {14, 9}});
        p.drawLine(16, 5, 20, 9);
        break;
    case Symbol::Eye:
    case Symbol::Hidden:
        path.moveTo(2, 12);
        path.cubicTo(7, 3, 17, 3, 22, 12);
        path.cubicTo(17, 21, 7, 21, 2, 12);
        p.drawPath(path);
        p.drawEllipse(QPointF(12, 12), 3, 3);
        if (symbol == Symbol::Hidden) p.drawLine(3, 3, 21, 21);
        break;
    case Symbol::Lock:
        rect(5, 10, 14, 11, 2);
        p.drawArc(QRectF(8, 3, 8, 12), 0, 180 * 16);
        p.drawLine(12, 14, 12, 17);
        break;
    case Symbol::Check: check(); break;
    case Symbol::Info:
        p.drawEllipse(QPointF(12, 12), 9, 9);
        p.drawPoint(12, 8);
        p.drawLine(12, 11, 12, 16);
        break;
    case Symbol::Down: p.drawPolyline(QPolygonF{{6, 9}, {12, 15}, {18, 9}}); break;
    }
    p.end();
    return QIcon(image);
}
}
