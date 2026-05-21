#include <iostream>
#include <string>
using namespace std;

struct ClothingItem {
    int id;
    string name;
    string category;
    string color;
    string occasion;

    ClothingItem* next;
};

ClothingItem* head = NULL;

struct QueueNode {
    string outfit;
    QueueNode* next;
};

QueueNode* frontQ = NULL;
QueueNode* rearQ = NULL;

struct StackNode {
    string outfit;
    StackNode* next;
};

StackNode* topS = NULL;

void addItem() {
    ClothingItem* newItem = new ClothingItem();

    cout << "\nEnter Item ID: ";
    cin >> newItem->id;
    cin.ignore();

    cout << "Enter Item Name: ";
    getline(cin, newItem->name);

    cout << "Enter Category (Casual/Formal/Party/Winter): ";
    getline(cin, newItem->category);

    cout << "Enter Color: ";
    getline(cin, newItem->color);

    cout << "Enter Occasion: ";
    getline(cin, newItem->occasion);

    newItem->next = NULL;

    if (head == NULL) {
        head = newItem;
    } else {
        ClothingItem* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newItem;
    }

    cout << "\nClothing Item Added Successfully!\n";
}

void displayItems() {
    if (head == NULL) {
        cout << "\nWardrobe is Empty!\n";
        return;
    }

    ClothingItem* temp = head;

    cout << "\n===== Wardrobe Items =====\n";

    while (temp != NULL) {
        cout << "\nID: " << temp->id;
        cout << "\nName: " << temp->name;
        cout << "\nCategory: " << temp->category;
        cout << "\nColor: " << temp->color;
        cout << "\nOccasion: " << temp->occasion;
        cout << "\n----------------------\n";

        temp = temp->next;
    }
}

void searchItem() {
    if (head == NULL) {
        cout << "\nNo Items Available!\n";
        return;
    }

    string searchName;
    cin.ignore();

    cout << "\nEnter Item Name to Search: ";
    getline(cin, searchName);

    ClothingItem* temp = head;
    bool found = false;

    while (temp != NULL) {
        if (temp->name == searchName) {
            cout << "\nItem Found!\n";

            cout << "ID: " << temp->id << endl;
            cout << "Name: " << temp->name << endl;
            cout << "Category: " << temp->category << endl;
            cout << "Color: " << temp->color << endl;
            cout << "Occasion: " << temp->occasion << endl;

            found = true;
            break;
        }

        temp = temp->next;
    }

    if (!found) {
        cout << "\nItem Not Found!\n";
    }
}

void sortItems() {
    if (head == NULL) {
        cout << "\nNo Items to Sort!\n";
        return;
    }

    ClothingItem* i;
    ClothingItem* j;

    for (i = head; i != NULL; i = i->next) {
        for (j = i->next; j != NULL; j = j->next) {

            if (i->name > j->name) {

                swap(i->id, j->id);
                swap(i->name, j->name);
                swap(i->category, j->category);
                swap(i->color, j->color);
                swap(i->occasion, j->occasion);
            }
        }
    }

    cout << "\nItems Sorted Successfully!\n";
}

void removeItem() {
    if (head == NULL) {
        cout << "\nWardrobe is Empty!\n";
        return;
    }

    int removeID;

    cout << "\nEnter Item ID to Remove: ";
    cin >> removeID;

    ClothingItem* temp = head;
    ClothingItem* prev = NULL;

    if (temp != NULL && temp->id == removeID) {
        head = temp->next;
        delete temp;

        cout << "\nItem Removed Successfully!\n";
        return;
    }

    while (temp != NULL && temp->id != removeID) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "\nItem Not Found!\n";
        return;
    }

    prev->next = temp->next;
    delete temp;

    cout << "\nItem Removed Successfully!\n";
}

void planOutfit() {
    QueueNode* newNode = new QueueNode();

    cin.ignore();

    cout << "\nEnter Outfit Plan: ";
    getline(cin, newNode->outfit);

    newNode->next = NULL;

    if (rearQ == NULL) {
        frontQ = rearQ = newNode;
    } else {
        rearQ->next = newNode;
        rearQ = newNode;
    }

    cout << "\nOutfit Planned Successfully!\n";
}

void viewPlannedOutfits() {
    if (frontQ == NULL) {
        cout << "\nNo Planned Outfits!\n";
        return;
    }

    QueueNode* temp = frontQ;

    cout << "\n===== Planned Outfits =====\n";

    while (temp != NULL) {
        cout << "- " << temp->outfit << endl;
        temp = temp->next;
    }
}

void addRecentlyWorn() {
    StackNode* newNode = new StackNode();

    cin.ignore();

    cout << "\nEnter Recently Worn Outfit: ";
    getline(cin, newNode->outfit);

    newNode->next = topS;
    topS = newNode;

    cout << "\nAdded to Recently Worn!\n";
}

void viewRecentlyWorn() {
    if (topS == NULL) {
        cout << "\nNo Recently Worn Outfits!\n";
        return;
    }

    StackNode* temp = topS;

    cout << "\n===== Recently Worn Outfits =====\n";

    while (temp != NULL) {
        cout << "- " << temp->outfit << endl;
        temp = temp->next;
    }
}

void recommendOutfit() {
    string occasion;

    cin.ignore();

    cout << "\nEnter Occasion: ";
    getline(cin, occasion);

    ClothingItem* temp = head;

    bool found = false;

    cout << "\nRecommended Outfits:\n";

    while (temp != NULL) {

        if (temp->occasion == occasion) {

            cout << "- " << temp->name
                 << " (" << temp->category
                 << ", " << temp->color << ")\n";

            found = true;
        }

        temp = temp->next;
    }

    if (!found) {
        cout << "No Matching Outfit Found!\n";
    }
}

int main() {

    int choice;

    do {

        cout << "\n====================================";
        cout << "\n SMART WARDROBE MANAGEMENT SYSTEM";
        cout << "\n====================================";

        cout << "\n1. Add Clothing Item";
        cout << "\n2. Display All Clothes";
        cout << "\n3. Search Clothing Item";
        cout << "\n4. Sort Wardrobe Items";
        cout << "\n5. Plan Outfit";
        cout << "\n6. View Planned Outfits";
        cout << "\n7. Add Recently Worn Outfit";
        cout << "\n8. View Recently Worn Outfits";
        cout << "\n9. Occasion-Based Recommendation";
        cout << "\n10. Remove Clothing Item";
        cout << "\n11. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            addItem();
            break;

        case 2:
            displayItems();
            break;

        case 3:
            searchItem();
            break;

        case 4:
            sortItems();
            break;

        case 5:
            planOutfit();
            break;

        case 6:
            viewPlannedOutfits();
            break;

        case 7:
            addRecentlyWorn();
            break;

        case 8:
            viewRecentlyWorn();
            break;

        case 9:
            recommendOutfit();
            break;

        case 10:
            removeItem();
            break;

        case 11:
            cout << "\nExiting System...\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 11);

    return 0;
}
```
