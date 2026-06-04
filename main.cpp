#include <iostream>
#include <string>
#include <unordered_map>
#include <sqlite3.h>
// #include <windows.h>
//#include <vector>
using namespace std;
void Main_menu(){
    cout << "Welcome to the Main Menu!" << endl;
    cout << "1. Add record (add)" << endl;
    cout << "2. Update record (update)" << endl;
    cout << "3. Delete record (delete)" << endl;
    cout << "4. Weekly records (weekly)" << endl;
    cout << "5. Daily records (daily)" << endl;
    cout << "6. All records (all)" << endl;
    cout << "7. Exit (exit)" << endl;

    string command;
    cout << "Enter your command: ";
    cin >> command;
    if (command == "add") {
        // Call the function to add a record
        cout << "Adding a record..." << endl;
    } else if (command == "update") {
        // Call the function to update a record
        cout << "Updating a record..." << endl;
    } else if (command == "delete") {
        // Call the function to delete a record
        cout << "Deleting a record..." << endl;
    } else if (command == "weekly") {
        // Call the function to display weekly records
        cout << "Displaying weekly records..." << endl;
    } else if (command == "daily") {
        // Call the function to display daily records
        cout << "Displaying daily records..." << endl;
    } else if (command == "all") {
        // Call the function to display all records
        cout << "Displaying all records..." << endl;
    } else {
        cout << "Invalid command. Please try again." << endl;
    }
    if (command == "exit") {
        cout << "Exiting the program. Goodbye!" << endl;
        exit(0);
    }
    else {
        cout << "Invalid command. Please try again." << endl;
    }

}
void execute(sqlite3* db, const char* sql)
{
    char* errMsg = 0;

    int rc = sqlite3_exec(db, sql, 0, 0, &errMsg);

    if (rc != SQLITE_OK)
    {
        cerr << "SQL error: " << errMsg << endl;
        sqlite3_free(errMsg);
    }
    
}

int callback(void* NotUsed, int argc, char** argv, char** azColName)
{
    for (int i = 0; i < argc; i++)
    {
        cout << azColName[i] << ": "
             << (argv[i] ? argv[i] : "NULL")
             << endl;
    }

    cout << "-------------------\n";

    return 0;
}

void add_record(sqlite3* db) {
    // Code to add a record to the database
     string date;
    cout << "Enter the date: ";
    cin >> date;

    string subject;
    cout << "Enter the subject: ";
    cin >> subject;

    string homework;
    cout << "Enter the homework: ";
    getline(cin, homework);

    int score;
    cout << "Enter the score(2-12): ";
    cin >> score;

    string sql = "INSERT INTO records (date, subject, homework, score) VALUES ('" + date + "', '" + subject + "', '" + homework + "', " + to_string(score) + ");";
    execute(db, sql.c_str());
    

}

void update_record(sqlite3* db ) {
    int id;
    cout << "Enter the ID of the record to update: ";
    cin >> id;

     string date_new;
    cout << "Enter the date_: ";
    cin >> date_new;

    string subject_new;
    cout << "Enter the subject: ";
    cin >> subject_new;

    string homework_new;
    cout << "Enter the homework: ";
    getline(cin, homework_new);

    int score_new;
    cout << "Enter the score(2-12): "; 
    cin >> score_new;
    string sql = "UPDATE records SET score = " + to_string(score_new) + "  date = '" + date_new + "' subject = '" + subject_new + "'" " homework = '" + homework_new + "'" + " WHERE id = " + to_string(id)+";"; // Example: Update the score of the record with the specified date and subject
    execute(db, sql.c_str());
}

void delete_record(sqlite3* db) {
    int id;
    cout << "Enter the ID of the record to delete: ";
    cin >> id;

     string date_new;
    cout << "Enter the date to delete: ";
    cin >> date_new;

    string subject_new;
    cout << "Enter the subject to delete: ";
    cin >> subject_new;

    string homework_new;
    cout << "Enter the homework to delete: ";
    getline(cin, homework_new);

    int score_new;
    cout << "Enter the score(2-12) to delete: "; 
    cin >> score_new;
    string sql = "DELETE FROM records WHERE date = '" + date_new + "' subject = '" + subject_new + "' homework = '" + homework_new + "' score = " + to_string(score_new) + " id = " + to_string(id) + ";"; // Example: Delete the record with the specified date and subject
    execute(db, sql.c_str());
    cout << "Record deleted successfully." << endl;

}

void weakly_record(sqlite3* db){
    string date;
    cout << "Enter start date (YYYY-MM-DD): ";
    cin >> date;
    string sql = "SELECT * FROM records WHERE date BETWEEN '" + date + "' AND date('" + date + "', '+7 days');";
    cout << "Weekly records from " << date << ":\n";
    execute(db, sql.c_str());
    cout << "End of weekly records.\n";
}
void daily_record(sqlite3* db){
    string date;
    cout << "Enter the date (YYYY-MM-DD): ";
    cin >> date;
    string sql = "SELECT * FROM records WHERE date = '" + date + "';";
    cout << "Daily records for " << date << ":\n";
    execute(db, sql.c_str());
    cout << "End of daily records.\n";
}
void all_record(sqlite3* db){
    string sql = "SELECT * FROM records;";
    cout << "All records:\n";
    execute(db, sql.c_str());
}





int main() {
  sqlite3* db;

    int rc = sqlite3_open("records.db", &db);
    if (rc != SQLITE_OK) {
        cerr << "Cannot open database: " << sqlite3_errmsg(db) << endl;
        return 1;
    }

    string createTable = 
        "CREATE TABLE IF NOT EXISTS records ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "date TEXT NOT NULL,"
        "subject TEXT NOT NULL,"
        "homework TEXT,"
        "score INTEGER);";
    execute(db, createTable.c_str());

    string command;
    while (true) {
        cout << "\n=== Main Menu ===" << endl;
        cout << "add / update / delete / weekly / daily / all / exit" << endl;
        cout << "Command: ";
        cin >> command;

        if      (command == "add")    add_record(db);
        else if (command == "update") update_record(db);
        else if (command == "delete") delete_record(db);
        else if (command == "weekly") weakly_record(db);
        else if (command == "daily")  daily_record(db);
        else if (command == "all")    all_record(db);
        else if (command == "exit")   break;
        else cout << "Unknown command." << endl;
    }

    sqlite3_close(db);
    cout << "Goodbye!" << endl;


    return 0;
}