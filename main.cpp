#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;

struct Item {
    char name[50];
    char description[100];
    char location[50];
    char personName[50];
    char phone[15];
};

Item lostItems[100], foundItems[100];
int lostCount = 0, foundCount = 0;

// convert to lowercase
void toLower(char str[]) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// case-insensitive compare
int compareIgnoreCase(char a[], char b[]) {
    char x[100], y[100];
    strcpy(x, a);
    strcpy(y, b);
    toLower(x);
    toLower(y);
    return strcmp(x, y);
}

// match score
int matchScore(char a[], char b[]) {
    char x[100], y[100];
    strcpy(x, a);
    strcpy(y, b);
    toLower(x);
    toLower(y);

    if (strstr(x, y) || strstr(y, x))
        return 2;

    return 0;
}

// add lost item
void addLostItem() {
    cin.ignore(); // fix input bug

    cout << "\nEnter Item Name: ";
    cin.getline(lostItems[lostCount].name, 50);

    cout << "Enter Description: ";
    cin.getline(lostItems[lostCount].description, 100);

    cout << "Enter Location: ";
    cin.getline(lostItems[lostCount].location, 50);

    cout << "Owner Name: ";
    cin.getline(lostItems[lostCount].personName, 50);

    cout << "Phone: ";
    cin.getline(lostItems[lostCount].phone, 15);

    lostCount++;
}

// add found item
void addFoundItem() {
    cin.ignore(); // fix input bug

    cout << "\nEnter Item Name: ";
    cin.getline(foundItems[foundCount].name, 50);

    cout << "Enter Description: ";
    cin.getline(foundItems[foundCount].description, 100);

    cout << "Enter Location: ";
    cin.getline(foundItems[foundCount].location, 50);

    cout << "Finder Name: ";
    cin.getline(foundItems[foundCount].personName, 50);

    cout << "Phone Number: ";
    cin.getline(foundItems[foundCount].phone, 15);

    foundCount++;
}

// MATCH FUNCTION
void findMyItem() {

    char name[50], itemName[50], location[50];

    cin.ignore(); // fix input bug

    cout << "\nEnter Your Name: ";
    cin.getline(name, 50);

    cout << "Enter Lost Item Name: ";
    cin.getline(itemName, 50);

    cout << "Enter Location: ";
    cin.getline(location, 50);

    int userIndex = -1;

    // find user's lost item
    for (int i = 0; i < lostCount; i++) {
        if (compareIgnoreCase(lostItems[i].personName, name) == 0 &&
            compareIgnoreCase(lostItems[i].name, itemName) == 0 &&
            compareIgnoreCase(lostItems[i].location, location) == 0) {

            userIndex = i;
            break;
        }
    }

    if (userIndex == -1) {
        cout << "\nNo lost record found!\n";
        return;
    }

    //  BEST MATCH LOGIC
    int bestIndex = -1;
    int bestScore = 0;

    for (int j = 0; j < foundCount; j++) {

        int score = matchScore(lostItems[userIndex].description,
                               foundItems[j].description);

        if (compareIgnoreCase(lostItems[userIndex].name, foundItems[j].name) == 0)
            score += 2;

        if (compareIgnoreCase(lostItems[userIndex].location, foundItems[j].location) == 0)
            score += 1;

        if (score > bestScore) {
            bestScore = score;
            bestIndex = j;
        }
    }

    if (bestIndex != -1 && bestScore >= 2) {

        int j = bestIndex;

        // PRIORITY CHECK
        for (int k = 0; k < userIndex; k++) {

            int earlierScore = matchScore(lostItems[k].description,
                                          foundItems[j].description);

            if (compareIgnoreCase(lostItems[k].name, foundItems[j].name) == 0)
                earlierScore += 2;

            if (compareIgnoreCase(lostItems[k].location, foundItems[j].location) == 0)
                earlierScore += 1;

            if (earlierScore >= 2) {
                cout << "\n Item already assigned to earlier report!\n";
                return;
            }
        }

        cout << "\n Your item is found!\n";
        cout << "\nFinder Name: " << foundItems[j].personName << endl;
        cout << "Phone: " << foundItems[j].phone << endl;

        int choice;
        cout << "\nConfirm claim? (1=Yes / 0=No): ";
        cin >> choice;

        if (choice == 1) {

            cout << "\n Item returned successfully!\n";

            // remove found item
            for (int x = j; x < foundCount - 1; x++) {
                foundItems[x] = foundItems[x + 1];
            }
            foundCount--;

            // remove lost item
            for (int x = userIndex; x < lostCount - 1; x++) {
                lostItems[x] = lostItems[x + 1];
            }
            lostCount--;

            return;
        }
    }

    cout << "\n No matching item found!\n";
}

// MAIN
int main() {
    int ch;

    do {
        cout << "\n===== Smart Lost & Found =====\n";
        cout << "1. Lost Item\n";
        cout << "2. Found Item\n";
        cout << "3. Matches\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> ch;

        switch (ch) {
            case 1: addLostItem(); break;
            case 2: addFoundItem(); break;
            case 3: findMyItem(); break;
        }

    } while (ch != 4);

    return 0;
}