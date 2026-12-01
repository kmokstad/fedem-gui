#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QTreeWidget>
#include <QMenu>
#include <QAction>
#include <QInputDialog>
#include <QDebug>


class MainWindow : public QMainWindow
{
  Q_OBJECT

public:
  MainWindow(QWidget* parent = nullptr) : QMainWindow(parent)
  {
    // Create central widget and layout
    QWidget* central = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(central);

    tree = new QTreeWidget(central);
    tree->setHeaderLabel("My List");

    // Add tree to layout
    layout->addWidget(tree);

    this->setCentralWidget(central);

    // Add initial items
    QTreeWidgetItem* item1 = new QTreeWidgetItem();
    item1->setText(0, "First item");
    tree->addTopLevelItem(item1);

    QTreeWidgetItem* item2 = new QTreeWidgetItem();
    item2->setText(0, "Second item");
    tree->addTopLevelItem(item2);

    // Enable context menu
    tree->setContextMenuPolicy(Qt::CustomContextMenu);

    connect(tree, &QTreeWidget::customContextMenuRequested,
            this, &MainWindow::showContextMenu);

    this->setWindowTitle("QTreeWidget Test");
    this->resize(500, 350);
  }

private slots:
  void showContextMenu(const QPoint& pos)
  {
    QTreeWidgetItem* item = tree->itemAt(pos);

    QMenu menu(this);

    QAction* addAction = menu.addAction("Add item");
    QAction* deleteAction = nullptr;

    if (item)
    {
      menu.addSeparator();
      deleteAction = menu.addAction("Delete item");
    }

    QAction* selected = menu.exec(tree->viewport()->mapToGlobal(pos));

    if (selected == addAction)
      this->addItem(item);
    else if (selected == deleteAction)
      this->deleteItem(item);
  }

  void addItem(QTreeWidgetItem* parentItem)
  {
    bool ok;
    QString text = QInputDialog::getText(this, "Add item", "Enter item name:",
                                         QLineEdit::Normal, "", &ok);
    if (!ok || text.trimmed().isEmpty())
      return;

    QTreeWidgetItem* newItem = new QTreeWidgetItem();
    newItem->setText(0, text);

    if (parentItem)
    {
      parentItem->addChild(newItem);
      parentItem->setExpanded(true);
    }
    else
      tree->addTopLevelItem(newItem);

    // Select the newly created item
    tree->setCurrentItem(newItem);
    tree->setFocus();
  }

  void deleteItem(QTreeWidgetItem *item)
  {
    if (!item) return;

    if (QTreeWidgetItem* parent = item->parent(); parent)
      delete parent->takeChild(parent->indexOfChild(item));
    else
      delete tree->takeTopLevelItem(tree->indexOfTopLevelItem(item));
  }

private:
  QTreeWidget* tree;
};


int main(int argc, char** argv)
{
  QApplication app(argc, argv);

  MainWindow window;
  window.show();

  return app.exec();
}

#include "main.moc"
