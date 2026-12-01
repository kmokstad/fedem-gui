#include <QApplication>
#include <QTreeWidget>
#include <QVBoxLayout>
#include <QDebug>


int main (int argc, char** argv)
{
  QApplication app(argc, argv);

  // Create main window
  QWidget window;
  window.setWindowTitle("QTreeWidget Test");
  window.resize(500, 350);

  // Create layout
  QVBoxLayout* layout = new QVBoxLayout(&window);

  // Create tree widget
  QTreeWidget* tree = new QTreeWidget();

  tree->setHeaderLabel("My List");

  // Add items
  QTreeWidgetItem* item1 = new QTreeWidgetItem();
  item1->setText(0, "First item");
  tree->addTopLevelItem(item1);

  QTreeWidgetItem* item2 = new QTreeWidgetItem();
  item2->setText(0, "Second item");
  tree->addTopLevelItem(item2);

  // Add tree to layout
  layout->addWidget(tree);

  // Diagnostics
  qDebug() << "Tree size: " << tree->size();
  qDebug() << "Item 1 height: " << tree->visualItemRect(item1).height();
  qDebug() << "Item 2 height: " << tree->visualItemRect(item2).height();

  window.show();

  return app.exec();
}
