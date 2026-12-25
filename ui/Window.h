#pragma once
#include "Report.h"
#include <QFutureWatcher>
#include <QHash>
#include <QWidget>

class QBoxLayout;
class QComboBox;
class QGridLayout;
class QLabel;
class QLineEdit;
class QPushButton;
class QToolButton;

namespace ui {
class Window final : public QWidget {
public:
    Window();
    void refresh();
    void display(inventory::Report report);

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    struct Field {
        QLineEdit* editor;
        QToolButton* copy;
        QString value;
        bool sensitive;
    };
    void addField(QGridLayout* grid, const QString& key, const QString& title, bool sensitive = true);
    QComboBox* addSelector(QGridLayout* grid, const QString& name, const QString& caption);
    void setValue(const QString& key, const std::wstring& text);
    void render(Field& field);
    void showSelections();
    void mask(bool hide);

    inventory::Report report_;
    QFutureWatcher<inventory::Report> watcher_;
    QHash<QString, Field> fields_;
    QBoxLayout* columns_ = nullptr;
    QPushButton* refresh_ = nullptr;
    QPushButton* privacy_ = nullptr;
    QComboBox* drives_ = nullptr;
    QComboBox* adapters_ = nullptr;
    QLabel* tpmState_ = nullptr;
    QLabel* message_ = nullptr;
    QLabel* timestamp_ = nullptr;
};
}
