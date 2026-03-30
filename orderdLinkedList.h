#ifndef OLLIST_H
#define OLLIST_H

#include "linkedList.h"
#include "node.h"
#include <iostream>

template <class t>
class orderedLinkedList : public linkedList<t>
{
public:
    orderedLinkedList() : linkedList<t>() {}
    void insert(const t &newItem) override;
    void deleteNode(const t &deleteItem) override;
    bool search(const t &searchItem) const override;
};

template <class t>
void orderedLinkedList<t>::insert(const t &newItem)
{
    node<t> *newNode = new node<t>;
    newNode->data = new t(newItem);
    newNode->link = nullptr;

    // If list is empty
    if (this->first == nullptr)
    {
        this->first = newNode;
        this->last = newNode;
        this->count++;
        return;
    }

    // If newItem is smaller than the first item
    if (*newNode->data < *(this->first->data))
    {
        newNode->link = this->first;
        this->first = newNode;
        this->count++;
        return;
    }

    // Find the correct location
    node<t> *current = this->first;
    node<t> *previous = nullptr;
    while (current != nullptr && *(current->data) < *newNode->data)
    {
        previous = current;
        current = current->link;
    }

    newNode->link = current;
    if (previous != nullptr)
    {
        previous->link = newNode;
    }

    if (current == nullptr) // Inserted at the end
    {
        this->last = newNode;
    }

    this->count++;
}

template <class t>
void orderedLinkedList<t>::deleteNode(const t &deleteItem)
{
    if (this->first == nullptr)
    {
        std::cout << "Cannot delete from an empty list." << std::endl;
        return;
    }

    node<t> *current = this->first;
    node<t> *previous = nullptr;

    while (current != nullptr && *(current->data) != deleteItem)
    {
        previous = current;
        current = current->link;
    }

    if (current == nullptr)
    {
        std::cout << "Item not found." << std::endl;
        return;
    }

    if (previous == nullptr) // deleting first node
    {
        this->first = this->first->link;
        if (this->first == nullptr)
            this->last = nullptr;
    }
    else
    {
        previous->link = current->link;
        if (current->link == nullptr)
            this->last = previous;
    }

    delete current;
    this->count--;
}

template <class t>
bool orderedLinkedList<t>::search(const t &searchItem) const
{
    node<t> *current = this->first;
    while (current != nullptr)
    {
        if (*(current->data) == searchItem)
            return true;
        current = current->link;
    }
    return false;
}

#endif