#pragma once
#include <QColor>
#include <QIcon>

namespace ui {
enum class Symbol {
    Chip, Windows, Board, Drive, Shield, Copy, Refresh, Eye, Hidden, Lock, Check, Info, Down
};
QIcon icon(Symbol symbol, QColor ink, int size = 20);
}
