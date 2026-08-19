# Multiplayer Trivia Game

A team-developed multiplayer trivia application built as part of the **Magshimim Cyber Program**.

The project implements a client-server architecture with multiplayer game management, database integration, graphical user interfaces, and communication between clients and the server.

## Technologies

* **C++** – Server-side development and core game logic
* **C#** – Client-side development
* **WPF / MVVM** – Graphical user interface
* **SQLite** – Database management
* **JSON / nlohmann::json** – Data serialization and deserialization
* **Git** – Version control and collaborative development
* **Networking / Sockets** – Client-server communication
* **Crypto++** – Password hashing and cryptographic functionality

## Project Overview

The system consists of a server and multiple clients that communicate over the network.

Users can register and log in, create or join multiplayer rooms, participate in trivia games, and view game results and statistics.

The project was developed collaboratively using Git, including branches, merges, pull requests, and incremental feature development.

## Main Features

* User registration and authentication
* Multiplayer room creation and joining
* Client-server communication
* Multiplayer trivia games
* Question and answer management
* Game state management
* Player statistics
* Personal statistics and high scores
* Graphical user interface using WPF
* Database integration using SQLite
* JSON serialization and deserialization

## Architecture

The project is divided into several main components:

### Server

The server manages the central application logic, including:

* User management
* Room management
* Game management
* Client requests and responses
* Database access
* Player statistics
* Communication with connected clients

### Client

The client provides the graphical interface through which users can:

* Register and log in
* Create and join rooms
* View connected players
* Participate in games
* View results and statistics

The client was developed using **C# and WPF with the MVVM pattern**.

### Database

The application uses **SQLite** to store and manage persistent data such as users, questions, and statistics.

## Additional Features

The project also includes bonus functionality, including:

* Adding questions to the database from the client
* Password hashing in the database

## Demo

Video demonstrations of different versions of the project:

[View Demo Videos](https://drive.google.com/drive/u/0/folders/1wjf_WNApqSNEEok3EfqYY7P5xsdJ4BQE)

## Project Context

This project was developed as part of the **Magshimim Cyber Program** during a multi-week team development project.

The development process included collaborative Git workflows, incremental versioning, debugging, database integration, networking, and GUI development.

## Setup

### Prerequisites

* Visual Studio
* C++ development tools
* C# / .NET development environment
* SQLite
* Crypto++ for the cryptographic bonus functionality

### Crypto++ Installation

The project currently uses Crypto++ for its cryptographic functionality.

#### Install via NuGet

1. Open the project in Visual Studio.
2. Go to **Project → Manage NuGet Packages**.
3. Open the **Browse** tab.
4. Search for `cryptopp`.
5. Install the required Crypto++ package.

#### Configure the Linker

For the current Visual Studio configuration, the Crypto++ library path may need to be added manually:

**Project Properties → Linker → General → Additional Library Directories**

Add the directory containing `cryptopp.lib`.

Then add:

`cryptopp.lib`

under:

**Project Properties → Linker → Input → Additional Dependencies**

## Notes

The repository contains the project's development history, including multiple development branches and version milestones from the development process.
