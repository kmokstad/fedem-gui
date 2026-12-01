// SPDX-FileCopyrightText: 2023 SAP SE
//
// SPDX-License-Identifier: Apache-2.0
//
// This file is part of FEDEM - https://openfedem.org
////////////////////////////////////////////////////////////////////////////////

#include "FFuLib/FFuListView.H"
#include "FFuLib/FFuListViewItem.H"
#include "FFuLib/FFuPopUpMenu.H"
#include "FFuLib/FFuAuxClasses/FFuaIdentifiers.H"
#include <iostream>

bool FFuListView::skipSelectionUpdate = false;

//----------------------------------------------------------------------------

FFuListView::FFuListView()
{
  this->popUpMenu = NULL;
  this->tmpSelected = NULL;
}
//----------------------------------------------------------------------------

void FFuListView::permTotSelectListItems(const FFuListViewItems& totalSel, bool notify)
{
  this->clearListSelection(notify);

  if (this->isSglSelectionMode() && totalSel.size() > 1)
  {
    // This may happen happen if multiple items are selected in a list view
    // allowing for it, also are present in another view which only allow
    // single selection. In that case, select only the first item.
    this->permSelectListItem(totalSel.front(),true,notify);
  }
  else
  {
    if (this->tmpSelected)
      this->permSelectedDuringTmpSelection = totalSel;

    for (FFuListViewItem* item : totalSel)
    {
      std::cout <<"FFuListView::permTotSelectListItems(): "<< item->getItemText(0) << std::endl;
      this->permSelectListItem(item,true,notify);
    }
  }
}
//----------------------------------------------------------------------------

FFuListViewItems FFuListView::getSelectedListItems() const
{
  FFuListViewItems items;
  for (const std::pair<const int,FFuListViewItem*>& lvi : this->lviMap)
    if (lvi.second->isItemSelected())
      items.push_back(lvi.second);

  return items;
}
//----------------------------------------------------------------------------

FFuListViewItem* FFuListView::getListItemBefore(FFuListViewItem* itemsParent,
                                                int itemsListPosition) const
{
  if (itemsListPosition < 1) return NULL;

  FFuListViewItem* item;
  FFuListViewItem* last = NULL;

  if (itemsParent)
    item = itemsParent->getFirstChildItem();
  else
    item = this->getFirstChildItem();

  for (int pos = 0; item; pos++)
    if (pos+1 == itemsListPosition)
      return item;
    else {
      last = item;
      item = item->getNextSiblingItem();
    }

  return last;
}
//----------------------------------------------------------------------------

FFuListViewItems FFuListView::getListChildren(FFuListViewItem* parent) const
{
  FFuListViewItems items;
  FFuListViewItem* item;

  if (parent)
    item = parent->getFirstChildItem();
  else
    item = this->getFirstChildItem();

  while (item) {
    items.push_back(item);
    item = item->getNextSiblingItem();
  }

  return items;
}
//----------------------------------------------------------------------------

FFuListViewItems FFuListView::getAllListChildren(FFuListViewItem* parent) const
{
  FFuListViewItems items;

  if (!parent)
    for (const std::pair<const int,FFuListViewItem*>& lvi : this->lviMap)
      items.push_back(lvi.second);
  else // traversing the tree
    for (FFuListViewItem* item = parent->getFirstChildItem(); item;) {
      items.push_back(item);
      if (FFuListViewItem* firstChild = item->getFirstChildItem(); firstChild)
        item = firstChild;
      else if (FFuListViewItem* nextSib = item->getNextSiblingItem(); nextSib)
        item = nextSib;
      else {
	while ((item=item->getParentItem()) &&
	       item != parent &&
	       !item->getNextSiblingItem());
	if (item && item != parent)
	  item = item->getNextSiblingItem();
	else
	  item = NULL;
      }
    }

  return items;
}
//----------------------------------------------------------------------------

FFuListViewItem* FFuListView::getListItem(int itemId) const
{
  if (itemId < 0) return NULL;

  std::map<int,FFuListViewItem*>::const_iterator it = this->lviMap.find(itemId);
  return it == this->lviMap.end() ? NULL : it->second;
}
//----------------------------------------------------------------------------

FFuListViewItems FFuListView::arePresent(const FFuListViewItems& in) const
{
  FFuListViewItems present;

  for (FFuListViewItem* item : in)
    for (const std::pair<const int,FFuListViewItem*>& lvi : this->lviMap)
      if (item == lvi.second) {
	present.push_back(item);
	break;
      }

  return present;
}
//----------------------------------------------------------------------------

void FFuListView::deleteListItem(FFuListViewItem* item)
{
  if (!item) return;

  bool wasblocked = this->areLibSignalsBlocked();
  this->blockLibSignals(true);

  // Erase item and all item's children from the map
  for (FFuListViewItem* child : this->getAllListChildren(item))
    this->lviMap.erase(child->getItemId());
  this->lviMap.erase(item->getItemId());

  delete item; // takes also all children 

  this->blockLibSignals(wasblocked);
}
//----------------------------------------------------------------------------

void FFuListView::onPermSelectionChanged()
{
  this->permSelectionChangedEvent();
  this->permSelectionChangedCB.invoke();
}
//----------------------------------------------------------------------------

void FFuListView::onTmpSelectionChanged(FFuListViewItem* listItem)
{ 
  this->tmpSelectionChangedEvent(listItem);
  this->tmpSelectionChangedCB.invoke(listItem);
}
//----------------------------------------------------------------------------

void FFuListView::onMenuItemSelected(const FFuListViewItems& listItems,
				     FFuaCmdItem* menuItem)
{
  this->menuItemSelectedEvent(listItems,menuItem);
  this->menuItemSelectedCB.invoke(listItems,menuItem);
}
//----------------------------------------------------------------------------

void FFuListView::onListItemOpened(FFuListViewItem* listItem,bool open)
{
  this->listItemOpenedEvent(listItem,open);
  this->itemExpandedCB.invoke(listItem,open);
}
//----------------------------------------------------------------------------

void FFuListView::onListItemToggled(FFuListViewItem* listItem,int toggle)
{
  this->listItemToggledEvent(listItem,toggle);
  this->itemToggledCB.invoke(listItem,toggle);
}
//----------------------------------------------------------------------------

void FFuListView::executePopUp(FFuListViewItem* rMBItem)
{
  FFuListViewItems realSelected;
  if (!rMBItem) {
    // nonitem pick gives an empty permsel change from this listviev
    this->clearListSelection(false);
    this->onPermSelectionChanged();
  }
  else if (!rMBItem->isItemSelected()) {
    this->tmpSelectListItem(rMBItem,false);
    return;
  }
  else
    realSelected = this->getSelectedListItems();

  // Build menu
  this->rightMousePressed(rMBItem);
  if (popUpMenu->isMenuEmpty())
    return;

  this->clearListSelection(false);
  skipSelectionUpdate = true;
  FFuaCmdItem* id = popUpMenu->executeAtCursorPos();
  skipSelectionUpdate = false;
  if (id && !menuItemSelectedCB.empty())
    this->onMenuItemSelected(this->arePresent(realSelected),id);
}
//----------------------------------------------------------------------------

void FFuListView::tmpSelectListItem(FFuListViewItem* item, bool)
{
  if (!item || item == this->tmpSelected)
    return;

  FFuListViewItems realSelected = this->getSelectedListItems();

  this->onTmpSelectionChanged(item);
  this->permTotSelectListItems({item});
  //TODO mark realSelected in the viewport

  this->tmpSelected = item;

  // Build menu :  
  this->rightMousePressed(item);

  FFuaCmdItem* id = NULL;
  if (!this->popUpMenu->isMenuEmpty())
    id = this->popUpMenu->executeAtCursorPos();// may give a realselected change
  
  this->tmpSelected = NULL;
  this->onTmpSelectionChanged(NULL);

  if (!permSelectedDuringTmpSelection.empty()) {
    this->permTotSelectListItems(this->arePresent(permSelectedDuringTmpSelection));
    this->permSelectedDuringTmpSelection.clear();
  }
  else
    this->permTotSelectListItems(this->arePresent(realSelected));

  if (id && !this->menuItemSelectedCB.empty())
    this->onMenuItemSelected(this->arePresent({item}),id);
}
//----------------------------------------------------------------------------
