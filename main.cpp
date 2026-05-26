#include <iostream>
#include <string>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

const string SUPABASE_URL = "XXX";
const string SUPABASE_KEY = "XXX";
const string TABLE_URL = SUPABASE_URL + "/rest/v1/tasks";

// This function receives the response from Supabase and stores it in a string
size_t writeCallback(void* contents, size_t size, size_t nmemb, string* output) {
    size_t totalSize = size * nmemb;
    output->append((char*)contents, totalSize);
    return totalSize;
}

// This function creates the common headers needed for Supabase requests
curl_slist* createHeaders() {
    curl_slist* headers = nullptr;

    string apiKeyHeader = "apikey: " + SUPABASE_KEY;
    string authHeader = "Authorization: Bearer " + SUPABASE_KEY;

    headers = curl_slist_append(headers, apiKeyHeader.c_str());
    headers = curl_slist_append(headers, authHeader.c_str());
    headers = curl_slist_append(headers, "Content-Type: application/json");
    headers = curl_slist_append(headers, "Prefer: return=representation");

    return headers;
}

// This function sends an HTTP request to Supabase
string sendRequest(const string& url, const string& method, const string& body = "") {
    CURL* curl = curl_easy_init();
    string response;

    if (!curl) {
        cout << "Error starting curl." << endl;
        return "";
    }

    curl_slist* headers = createHeaders();

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    if (method == "POST") {
        curl_easy_setopt(curl, CURLOPT_POST, 1L);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());
    } else if (method == "PATCH") {
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "PATCH");
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());
    } else if (method == "DELETE") {
        curl_easy_setopt(curl, CURLOPT_CUSTOMREQUEST, "DELETE");
    }

    CURLcode result = curl_easy_perform(curl);

    if (result != CURLE_OK) {
        cout << "Curl error: " << curl_easy_strerror(result) << endl;
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    return response;
}

// This function shows the main menu
void displayMenu() {
    cout << "\n===== Supabase Task Manager =====" << endl;
    cout << "1. Add task" << endl;
    cout << "2. View tasks" << endl;
    cout << "3. Mark task as completed" << endl;
    cout << "4. Delete task" << endl;
    cout << "5. Exit" << endl;
    cout << "Choose an option: ";
}

// This function adds a new task to the Supabase database
void addTask() {
    string description;

    cout << "Enter the task description: ";
    cin.ignore();
    getline(cin, description);

    if (description.empty()) {
        cout << "Task cannot be empty." << endl;
        return;
    }

    json newTask;
    newTask["description"] = description;
    newTask["completed"] = false;

    string response = sendRequest(TABLE_URL, "POST", newTask.dump());

    if (!response.empty()) {
        cout << "Task added to Supabase." << endl;
    } else {
        cout << "Task may not have been added. Check Supabase settings." << endl;
    }
}

// This function displays all tasks from the Supabase database
void viewTasks() {
    string url = TABLE_URL + "?select=*&order=id.asc";
    string response = sendRequest(url, "GET");

    if (response.empty()) {
        cout << "No response from Supabase." << endl;
        return;
    }

    try {
        json tasks = json::parse(response);

        if (tasks.empty()) {
            cout << "No tasks available." << endl;
            return;
        }

        cout << "\nYour Tasks:" << endl;

        for (const auto& task : tasks) {
            int id = task["id"];
            string description = task["description"];
            bool completed = task["completed"];

            cout << id << ". ";
            if (completed) {
                cout << "[X] ";
            } else {
                cout << "[ ] ";
            }
            cout << description << endl;
        }
    } catch (...) {
        cout << "Error reading tasks from Supabase." << endl;
        cout << response << endl;
    }
}

// This function marks a task as completed in Supabase
void completeTask() {
    int id;

    viewTasks();

    cout << "Enter the task ID to mark as completed: ";
    cin >> id;

    json updatedTask;
    updatedTask["completed"] = true;

    string url = TABLE_URL + "?id=eq." + to_string(id);
    string response = sendRequest(url, "PATCH", updatedTask.dump());

    if (!response.empty()) {
        cout << "Task marked as completed." << endl;
    } else {
        cout << "Task may not have been updated. Check the task ID." << endl;
    }
}

// This function deletes a task from Supabase
void deleteTask() {
    int id;

    viewTasks();

    cout << "Enter the task ID to delete: ";
    cin >> id;

    string url = TABLE_URL + "?id=eq." + to_string(id);
    string response = sendRequest(url, "DELETE");

    cout << "Delete request sent to Supabase." << endl;
}

// Main program
int main() {
    int choice = 0;

    curl_global_init(CURL_GLOBAL_DEFAULT);

    cout << "Welcome to the Supabase C++ Task Manager!" << endl;

    while (choice != 5) {
        displayMenu();
        cin >> choice;

        if (choice == 1) {
            addTask();
        } else if (choice == 2) {
            viewTasks();
        } else if (choice == 3) {
            completeTask();
        } else if (choice == 4) {
            deleteTask();
        } else if (choice == 5) {
            cout << "Goodbye!" << endl;
        } else {
            cout << "Invalid option. Please try again." << endl;
        }
    }

    curl_global_cleanup();

    return 0;
}