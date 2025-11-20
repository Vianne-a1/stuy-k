
/* 


    -read_csv
        Read the contents of the nyc_pop.csv file (this is text).
        Store each piece of data using the following struct (exactly) :

        struct pop_entry {
          int year;
          int population;
          char boro[20];
        };

        Create & write a new file nyc_pop.dat containing the population data using struct pop_entry . This file should contain byte data.
        If the file already exists, overwrite the existing one.
    -read_data
        Read the contents of the data file into an array of struct pop_entry values. This array should be dynamically allocated based on the file size.
        Display the data in human-readable format, provide a number for each data entry when displaying.
    -add_data
        Ask the user for new data to put into a struct pop_entry value.
        The data should be entered to stdin on one line in the format: Year population borough. (see note at end)
        Append the entry in the data file (not the csv).
    -update_data
        Start by showing the dat file just like -read_data .
        Then prompt the user to enter the corresponding number of an entry to modify.
        Then prompt the user for new data.
        The data should be entered to stdin on one line in the format: Year population borough.(see note at end)
        Update the entry in the data file (not the csv).
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct pop_entry {
    int year;
    int population;
    char boro[20];
};

void read_csv(const char *csv_filename, const char *dat_filename) {
    FILE *csv_file = fopen(csv_filename, "r");
    FILE *dat_file = fopen(dat_filename, "wb");
    if (!csv_file || !dat_file) {
        perror("Error opening file");
        return;
    }

    char line[256];
    struct pop_entry entry;
    const char *boroughs[] = {"Manhattan", "Brooklyn", "Queens", "The Bronx", "Staten Island"};

    // Read header line
    fgets(line, sizeof(line), csv_file);

    // Read data lines
    while (fgets(line, sizeof(line), csv_file)) {
        char *token = strtok(line, ",");
        entry.year = atoi(token);

        for (int i = 0; i < 5; ++i) {
            token = strtok(NULL, ",");
            entry.population = atoi(token);
            strcpy(entry.boro, boroughs[i]);
            fwrite(&entry, sizeof(struct pop_entry), 1, dat_file);
        }
    }

    fclose(csv_file);
    fclose(dat_file);
}

void read_data(const char *dat_filename) {
    FILE *dat_file = fopen(dat_filename, "rb");
    if (!dat_file) {
        perror("Error opening file");
        return;
    }

    struct pop_entry entry;
    int index = 0;

    while (fread(&entry, sizeof(struct pop_entry), 1, dat_file)) {
        printf("%d: year: %d\tboro: %s\tpop: %d\n", index++, entry.year, entry.boro, entry.population);
    }

    fclose(dat_file);
}

void add_data(const char *dat_filename) {
    FILE *dat_file = fopen(dat_filename, "ab");
    if (!dat_file) {
        perror("Error opening file");
        return;
    }

    struct pop_entry entry;
    printf("Enter year population borough: ");
    scanf("%d %d %19s", &entry.year, &entry.population, entry.boro);

    fwrite(&entry, sizeof(struct pop_entry), 1, dat_file);

    printf("Appended data to file: year: %d\tboro: %s\tpop: %d\n", entry.year, entry.boro, entry.population);

    fclose(dat_file);
}

void update_data(const char *dat_filename) {
    FILE *dat_file = fopen(dat_filename, "rb+");
    if (!dat_file) {
        perror("Error opening file");
        return;
    }

    struct pop_entry entry;
    int index = 0;

    printf("Current data:\n");
    while (fread(&entry, sizeof(struct pop_entry), 1, dat_file)) {
        printf("%d: year: %d\tboro: %s\tpop: %d\n", index++, entry.year, entry.boro, entry.population);
    }

    printf("Entry to update: ");
    int update_index;
    scanf("%d", &update_index);

    printf("Enter new year population borough: ");
    scanf("%d %d %19s", &entry.year, &entry.population, entry.boro);

    fseek(dat_file, update_index * sizeof(struct pop_entry), SEEK_SET);
    fwrite(&entry, sizeof(struct pop_entry), 1, dat_file);

    printf("File updated: year: %d\tboro: %s\tpop: %d\n", entry.year, entry.boro, entry.population);

    fclose(dat_file);
}

int main(int argc, char *argv[]) {
    const char *csv_filename = "nyc_pop.csv";
    const char *dat_filename = "nyc_pop.dat";

    if (argc != 2) {
        printf("Usage: %s -read_csv | -read_data | -add_data | -update_data\n", argv[0]);
        return 1;
    }

    if (strcmp(argv[1], "-read_csv") == 0) {
        read_csv(csv_filename, dat_filename);
    } else if (strcmp(argv[1], "-read_data") == 0) {
        read_data(dat_filename);
    } else if (strcmp(argv[1], "-add_data") == 0) {
        add_data(dat_filename);
    } else if (strcmp(argv[1], "-update_data") == 0) {
        update_data(dat_filename);
    } else {
        printf("Invalid option: %s\n", argv[1]);
        printf("Usage: %s -read_csv | -read_data | -add_data | -update_data\n", argv[0]);
        return 1;
    }

    return 0;
}
