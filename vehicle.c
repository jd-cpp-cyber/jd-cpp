#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure
struct Vehicle {
    char reg_no[20];
    char owner_name[50];
    char vehicle_type[20];
    char model[30];
};

//  Login System
void login() {
    char password[20];

    printf("Enter Password: ");
    scanf("%s", password);

    if (strcmp(password, "admin123") != 0) {
        printf("Wrong Password! Exiting...\n");
        exit(0);
    }

    printf("Login Successful!\n");
}

//  Menu
void menu() {
    printf("\n===== Vehicle Registration System =====\n");
    printf("1. Add Vehicle\n");
    printf("2. View All Vehicles\n");
    printf("3. Search Vehicle\n");
    printf("4. Update Vehicle\n");
    printf("5. Delete Vehicle\n");
    printf("6. Exit\n");
}

//  Add Vehicle
void addVehicle() {
    FILE *fp;
    struct Vehicle v;

    fp = fopen("vehicle.dat", "ab");

    printf("\nEnter Registration Number: ");
    scanf("%s", v.reg_no);

    getchar(); // clear buffer

    printf("Enter Owner Name: ");
    fgets(v.owner_name, sizeof(v.owner_name), stdin);

    printf("Enter Vehicle Type: ");
    fgets(v.vehicle_type, sizeof(v.vehicle_type), stdin);

    printf("Enter Model: ");
    fgets(v.model, sizeof(v.model), stdin);

    fwrite(&v, sizeof(v), 1, fp);
    fclose(fp);

    printf("Vehicle Added Successfully!\n");
}

//  View Vehicles
void viewVehicles() {
    FILE *fp;
    struct Vehicle v;

    fp = fopen("vehicle.dat", "rb");

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    printf("\n===== Vehicle Records =====\n");

    while (fread(&v, sizeof(v), 1, fp)) {
        printf("\n--------------------------\n");
        printf("Reg No   : %s", v.reg_no);
        printf("\nOwner    : %s", v.owner_name);
        printf("Type     : %s", v.vehicle_type);
        printf("Model    : %s", v.model);
    }

    fclose(fp);
}

//  Search Vehicle
void searchVehicle() {
    FILE *fp;
    struct Vehicle v;
    char reg[20];
    int found = 0;

    printf("\nEnter Registration Number: ");
    scanf("%s", reg);

    fp = fopen("vehicle.dat", "rb");

    while (fread(&v, sizeof(v), 1, fp)) {
        if (strcmp(v.reg_no, reg) == 0) {
            printf("\nVehicle Found!\n");
            printf("Owner: %s", v.owner_name);
            printf("Type : %s", v.vehicle_type);
            printf("Model: %s", v.model);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nVehicle Not Found!\n");

    fclose(fp);
}

//  Update Vehicle
void updateVehicle() {
    FILE *fp;
    struct Vehicle v;
    char reg[20];
    int found = 0;

    printf("\nEnter Registration Number to update: ");
    scanf("%s", reg);

    fp = fopen("vehicle.dat", "rb+");

    while (fread(&v, sizeof(v), 1, fp)) {
        if (strcmp(v.reg_no, reg) == 0) {

            printf("\nEnter New Owner Name: ");
            getchar();
            fgets(v.owner_name, sizeof(v.owner_name), stdin);

            printf("Enter New Vehicle Type: ");
            fgets(v.vehicle_type, sizeof(v.vehicle_type), stdin);

            printf("Enter New Model: ");
            fgets(v.model, sizeof(v.model), stdin);

            fseek(fp, -sizeof(v), SEEK_CUR);
            fwrite(&v, sizeof(v), 1, fp);

            printf("\nVehicle Updated Successfully!\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nVehicle Not Found!\n");

    fclose(fp);
}

// Delete Vehicle
void deleteVehicle() {
    FILE *fp, *temp;
    struct Vehicle v;
    char reg[20];
    int found = 0;

    printf("\nEnter Registration Number to delete: ");
    scanf("%s", reg);

    fp = fopen("vehicle.dat", "rb");
    temp = fopen("temp.dat", "wb");

    while (fread(&v, sizeof(v), 1, fp)) {
        if (strcmp(v.reg_no, reg) != 0) {
            fwrite(&v, sizeof(v), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("vehicle.dat");
    rename("temp.dat", "vehicle.dat");

    if (found)
        printf("\nVehicle Deleted Successfully!\n");
    else
        printf("\nVehicle Not Found!\n");
}

// Main Function
int main() {
    int choice;

    login();

    while (1) {
        menu();
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addVehicle(); break;
            case 2: viewVehicles(); break;
            case 3: searchVehicle(); break;
            case 4: updateVehicle(); break;
            case 5: deleteVehicle(); break;
            case 6:
                printf("\nExiting Program...\n");
                return 0;   // Proper termination
            default:
                printf("\nInvalid Choice!\n");
        }
    }

    return 0; // Safety return (good practice) 
}
