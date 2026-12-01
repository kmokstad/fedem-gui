#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QTimer>
#include <iostream>

#include "FFuLib/FFuQtComponents/FFuQtListView.H"
#include "FFuLib/FFuQtComponents/FFuQtListViewItem.H"
#include "FFuLib/FFuAuxClasses/FFuaCmdItem.H"
#include "FFuLib/FFuPopUpMenu.H"

class MainWindow;


static QTreeWidgetItem* fstItem = nullptr;
static QTreeWidgetItem* ourItem = nullptr;
static MainWindow*    ourWindow = nullptr;


class MyListView : public FFuQtListView
{
public:
  MyListView(QWidget* parent) : FFuQtListView(parent)
  {
    this->setHeaderLabel("My List");
  }

protected:
  void rightMousePressed(FFuListViewItem* item) override
  {
    FFuPopUpMenu* menu = this->getPopUpMenu();

    menu->deleteItems();
    menu->insertCmdItem(FFuaCmdItem::getCmdItem("add_item"));
    if ((ourItem = dynamic_cast<QTreeWidgetItem*>(item)))
    {
      menu->insertCmdItem(FFuaCmdItem::getCmdItem("add_child"));
      menu->insertCmdItem(FFuaCmdItem::getCmdItem("add_child1"));
      menu->insertCmdItem(NULL);
      menu->insertCmdItem(FFuaCmdItem::getCmdItem("delete_item"));
      std::cout <<"Selected "<< item->getItemText(0) << std::endl;
    }
  }
};


class MainWindow : public QMainWindow
{
  Q_OBJECT

public:
  MainWindow(QWidget* parent = nullptr) : QMainWindow(parent)
  {
    this->setWindowTitle("FFuListView Test");
    this->resize(500,350);

    // Create central widget and layout
    QWidget* central = new QWidget(this);
    QVBoxLayout* layout = new QVBoxLayout(central);

    tree = new MyListView(central);
    layout->addWidget(tree);

    this->setCentralWidget(central);

    // Add initial items
    FFuQtListViewItem* item1 = new FFuQtListViewItem(tree,nullptr,"First item");
    FFuQtListViewItem* item2 = new FFuQtListViewItem(tree,item1,"Second item");
    FFuQtListViewItem* item3 = new FFuQtListViewItem(tree,item2,"Third item");
    fstItem = item1;

    this->show();
  }

  void addItem(QTreeWidgetItem* parentItem, bool child = false)
  {
    static int count = 0;
    std::string label(child ? "Child item " : "New item ");
    label += std::to_string(++count);
    FFuListViewItem* parent = nullptr;
    FFuListViewItem* after = nullptr;
    if (child)
      parent = dynamic_cast<FFuQtListViewItem*>(parentItem);
    else
    {
      parent = dynamic_cast<FFuQtListViewItem*>(parentItem->parent());
      after  = dynamic_cast<FFuQtListViewItem*>(parentItem);
    }
    std::cout <<"Adding "<< label;
    if (parent) std::cout <<" as child of "<< parent->getItemText(0);
    if (after) std::cout <<" after "<< after->getItemText(0);
    std::cout << std::endl;
    FFuListViewItem* ffuItem = tree->createListItem(label.c_str(),parent,after);
    QTreeWidgetItem* newItem = dynamic_cast<FFuQtListViewItem*>(ffuItem);

    QTimer::singleShot(0, tree, [this,newItem]() {
                         tree->clearSelection();
                         newItem->setSelected(true);
                         tree->setCurrentItem(newItem);
                       });
  }

  void deleteItem(QTreeWidgetItem* item)
  {
    if (!item) return;

    if (QTreeWidgetItem* parent = item->parent(); parent)
      delete parent->takeChild(parent->indexOfChild(item));
    else
      delete tree->takeTopLevelItem(tree->indexOfTopLevelItem(item));
  }

private:
  FFuQtListView* tree;
};


int main (int argc, char** argv)
{
  FFuaCmdItem::init();
  FFuaCmdItem* cmdItem;

  cmdItem = new FFuaCmdItem("add_item");
  cmdItem->setText("Add item");
  cmdItem->setActivatedCB(FFaDynCB0S([](){ourWindow->addItem(ourItem,false);}));

  cmdItem = new FFuaCmdItem("add_child");
  cmdItem->setText("Add child item");
  cmdItem->setActivatedCB(FFaDynCB0S([](){ourWindow->addItem(ourItem,true);}));

  cmdItem = new FFuaCmdItem("add_child1");
  cmdItem->setText("Add child of first item");
  cmdItem->setActivatedCB(FFaDynCB0S([](){ourWindow->addItem(fstItem,true);}));

  cmdItem = new FFuaCmdItem("delete_item");
  cmdItem->setText("Delete item");
  cmdItem->setActivatedCB(FFaDynCB0S([](){ourWindow->deleteItem(ourItem);}));;

  QApplication app(argc,argv);
  ourWindow = new MainWindow();

  return app.exec();
}


#include "test_ffulistview.moc"
