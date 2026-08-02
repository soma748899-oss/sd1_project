#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RESTAURANT_FILE "restaurants.txt"

struct Restaurant {
    int id;
    char name[100];
    char location[100];
    char ownerName[100];
    char username[100];
    char password[100];
    char ownerEmail[100];
    char phone[20];
    char cuisine[50];
};

// Helpers
static void removeNewline(char str[])
{
    str[strcspn(str, "\n")] = '\0';
}

static int getInteger()
{
    int value;
    while (scanf("%d", &value) != 1)
    {
        printf("Invalid input! Enter a number: ");
        while (getchar() != '\n');
    }
    while (getchar() != '\n');
    return value;
}

// CRUD functions
void addRestaurant()
{
    struct Restaurant r;
    FILE *file;

    printf("\n--- Add New Restaurant ---\n");
    printf("Enter Restaurant ID: ");
    r.id = getInteger();

    printf("Enter Restaurant Name: ");
    fgets(r.name, sizeof(r.name), stdin);
    removeNewline(r.name);

    printf("Enter Location: ");
    fgets(r.location, sizeof(r.location), stdin);
    removeNewline(r.location);

    printf("Enter Owner Name: ");
    fgets(r.ownerName, sizeof(r.ownerName), stdin);
    removeNewline(r.ownerName);

    printf("Enter Username: ");
    fgets(r.username, sizeof(r.username), stdin);
    removeNewline(r.username);

    printf("Enter Password: ");
    fgets(r.password, sizeof(r.password), stdin);
    removeNewline(r.password);

    printf("Enter Owner Gmail: ");
    fgets(r.ownerEmail, sizeof(r.ownerEmail), stdin);
    removeNewline(r.ownerEmail);

    printf("Enter Phone Number: ");
    fgets(r.phone, sizeof(r.phone), stdin);
    removeNewline(r.phone);

    printf("Enter Cuisine Type: ");
    fgets(r.cuisine, sizeof(r.cuisine), stdin);
    removeNewline(r.cuisine);

    file = fopen(RESTAURANT_FILE, "a");
    if (!file)
    {
        printf("Error: could not open file.\n");
        return;
    }
    fprintf(file, "%d|%s|%s|%s|%s|%s|%s|%s|%s\n",
            r.id, r.name, r.location, r.ownerName, r.username, r.password, r.ownerEmail, r.phone, r.cuisine);
    fclose(file);
    printf("Restaurant added successfully.\n");
}

void viewRestaurants()
{
    struct Restaurant r;
    FILE *file = fopen(RESTAURANT_FILE, "r");
    if (!file)
    {
        printf("No restaurant data available.\n");
        return;
    }
    printf("\n--- Restaurant List ---\n");
    int count = 0;
    while (fscanf(file, "%d|%99[^|]|%99[^|]|%99[^|]|%99[^|]|%99[^|]|%99[^|]|%19[^|]|%49[^\n]\n",
                  &r.id, r.name, r.location, r.ownerName, r.username, r.password, r.ownerEmail, r.phone, r.cuisine) == 9)
    {
        count++;
        printf("\nID: %d\nName: %s\nLocation: %s\nOwner: %s\nUsername: %s\nPassword: %s\nGmail: %s\nPhone: %s\nCuisine: %s\n",
               r.id, r.name, r.location, r.ownerName, r.username, r.password, r.ownerEmail, r.phone, r.cuisine);
        printf("-------------------------\n");
    }
    if (count == 0) printf("No restaurant data found.\n");
    else printf("Total restaurants: %d\n", count);
    fclose(file);
}

void searchRestaurant()
{
    struct Restaurant r;
    int id, found = 0;
    FILE *file = fopen(RESTAURANT_FILE, "r");
    if (!file) { printf("No restaurant data available.\n"); return; }
    printf("Enter Restaurant ID to search: ");
    id = getInteger();
    while (fscanf(file, "%d|%99[^|]|%99[^|]|%99[^|]|%99[^|]|%99[^|]|%99[^|]|%19[^|]|%49[^\n]\n",
                  &r.id, r.name, r.location, r.ownerName, r.username, r.password, r.ownerEmail, r.phone, r.cuisine) == 9)
    {
        if (r.id == id)
        {
            found = 1;
            printf("\nFound:\nID: %d\nName: %s\nLocation: %s\nOwner: %s\nUsername: %s\nPassword: %s\nGmail: %s\nPhone: %s\nCuisine: %s\n",
                   r.id, r.name, r.location, r.ownerName, r.username, r.password, r.ownerEmail, r.phone, r.cuisine);
            break;
        }
    }
    if (!found) printf("Restaurant not found.\n");
    fclose(file);
}

void updateRestaurant()
{
    struct Restaurant r;
    int id, found = 0;
    FILE *file = fopen(RESTAURANT_FILE, "r");
    if (!file) { printf("No restaurant data available.\n"); return; }
    FILE *tmp = fopen("restaurant_tmp.txt", "w");
    if (!tmp) { printf("Could not create temp file.\n"); fclose(file); return; }
    printf("Enter Restaurant ID to update: ");
    id = getInteger();
    while (fscanf(file, "%d|%99[^|]|%99[^|]|%99[^|]|%99[^|]|%99[^|]|%99[^|]|%19[^|]|%49[^\n]\n",
                  &r.id, r.name, r.location, r.ownerName, r.username, r.password, r.ownerEmail, r.phone, r.cuisine) == 9)
    {
        if (r.id == id)
        {
            found = 1;
            printf("Enter New Name: "); fgets(r.name, sizeof(r.name), stdin); removeNewline(r.name);
            printf("Enter New Location: "); fgets(r.location, sizeof(r.location), stdin); removeNewline(r.location);
            printf("Enter New Owner Name: "); fgets(r.ownerName, sizeof(r.ownerName), stdin); removeNewline(r.ownerName);
            printf("Enter New Username: "); fgets(r.username, sizeof(r.username), stdin); removeNewline(r.username);
            printf("Enter New Password: "); fgets(r.password, sizeof(r.password), stdin); removeNewline(r.password);
            printf("Enter New Gmail: "); fgets(r.ownerEmail, sizeof(r.ownerEmail), stdin); removeNewline(r.ownerEmail);
            printf("Enter New Phone: "); fgets(r.phone, sizeof(r.phone), stdin); removeNewline(r.phone);
            printf("Enter New Cuisine: "); fgets(r.cuisine, sizeof(r.cuisine), stdin); removeNewline(r.cuisine);
        }
        fprintf(tmp, "%d|%s|%s|%s|%s|%s|%s|%s|%s\n",
                r.id, r.name, r.location, r.ownerName, r.username, r.password, r.ownerEmail, r.phone, r.cuisine);
    }
    fclose(file); fclose(tmp);
    remove(RESTAURANT_FILE);
    rename("restaurant_tmp.txt", RESTAURANT_FILE);
    if (found) printf("Restaurant updated successfully.\n"); else printf("Restaurant ID not found.\n");
}

void deleteRestaurant()
{
    struct Restaurant r;
    int id, found = 0;
    FILE *file = fopen(RESTAURANT_FILE, "r");
    if (!file) { printf("No restaurant data available.\n"); return; }
    FILE *tmp = fopen("restaurant_tmp.txt", "w");
    if (!tmp) { printf("Could not create temp file.\n"); fclose(file); return; }
    printf("Enter Restaurant ID to delete: ");
    id = getInteger();
    while (fscanf(file, "%d|%99[^|]|%99[^|]|%99[^|]|%99[^|]|%99[^|]|%99[^|]|%19[^|]|%49[^\n]\n",
                  &r.id, r.name, r.location, r.ownerName, r.username, r.password, r.ownerEmail, r.phone, r.cuisine) == 9)
    {
        if (r.id == id) { found = 1; continue; }
        fprintf(tmp, "%d|%s|%s|%s|%s|%s|%s|%s|%s\n",
                r.id, r.name, r.location, r.ownerName, r.username, r.password, r.ownerEmail, r.phone, r.cuisine);
    }
    fclose(file); fclose(tmp);
    remove(RESTAURANT_FILE);
    rename("restaurant_tmp.txt", RESTAURANT_FILE);
    if (found) printf("Restaurant deleted successfully.\n"); else printf("Restaurant ID not found.\n");
}

void restaurantMenu()
{
    int choice;
    while (1)
    {
        printf("\n===== Restaurant Manager =====\n");
        printf("1. Add Restaurant\n2. View Restaurants\n3. Search Restaurant\n4. Update Restaurant\n5. Delete Restaurant\n6. Exit\n");
        printf("Choose: ");
        choice = getInteger();
        switch (choice)
        {
            case 1: addRestaurant(); break;
            case 2: viewRestaurants(); break;
            case 3: searchRestaurant(); break;
            case 4: updateRestaurant(); break;
            case 5: deleteRestaurant(); break;
            case 6: return;
            default: printf("Invalid choice.\n");
        }
    }
}

int main(void)
{
    restaurantMenu();
    return 0;
}