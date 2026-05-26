# Overview

As a software engineer, I am working to improve my understanding of cloud databases and how a C++ program can connect to an online database.

This software is a cloud-based task manager written in C++. When the program runs, the user can add tasks, view all tasks, mark tasks as completed, and delete tasks. The tasks are stored in Supabase instead of only being saved locally on the computer.

My purpose for creating this software is to practice connecting C++ with a cloud database. This project helped me learn how to use HTTP requests, JSON data, libcurl, and Supabase REST API to create, read, update, and delete data from a cloud database.

[Software Demo Video](https://youtu.be/klzIeHkATW4)

# Cloud Database

For this project, I used Supabase as my cloud database. I created a `tasks` table with columns for the task ID, description, completed status, and creation time.

The program communicates with Supabase using REST API requests:

* `POST` to add a new task
* `GET` to view all tasks
* `PATCH` to mark a task as completed
* `DELETE` to remove a task

For security, the real Supabase URL and API key are not included in the public GitHub version of the code. In the public version, those values are replaced with `XXX`.

# Development Environment

I used Visual Studio Code to write and edit the program. I also used the VS Code integrated terminal to compile and run the software.

The programming language I used was C++. The program uses the `<iostream>`, `<string>`, `<curl/curl.h>`, and `<nlohmann/json.hpp>` libraries. I used `iostream` for input and output, `string` for text values, `libcurl` to send HTTP requests to Supabase, and `nlohmann/json` to create and read JSON data.

# Useful Websites

* [Supabase Documentation](https://supabase.com/docs)
* [Supabase REST API Documentation](https://supabase.com/docs/guides/api)
* [libcurl Documentation](https://curl.se/libcurl/c/)
* [nlohmann/json GitHub Documentation](https://github.com/nlohmann/json)
* [Visual Studio Code C++ Documentation](https://code.visualstudio.com/docs/languages/cpp)

# Future Work

* Add user login and authentication
* Add due dates for tasks
* Add task categories
* Improve input validation
* Store the Supabase URL and key in environment variables
* Improve security with Row Level Security policies