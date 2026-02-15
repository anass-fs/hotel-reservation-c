# Hotel Reservation System in C

This project implements a simple command-line based hotel reservation system in C. It allows managing rooms, clients, and reservations, as well as generating basic invoices.

## Features

The system provides the following functionalities, accessible through a main menu:

### 1. Room Management (`Gerer les chambres`)
- **Add a Room (`Ajouter une chambre`):** Allows adding new rooms with a unique number, type (Simple, Double, Suite), and price.
- **Modify a Room (`Modifier une chambre`):** Enables updating the type and price of an existing room identified by its number.
- **Consult Rooms (`Consulter les chambres`):** Displays a list of all rooms, showing their number, type, price, and current availability status (Free/Occupied).
- **Delete a Room (`Supprimer une chambre`):** Removes a room from the system, provided it is currently free.
- **Classify Rooms (`classifier chambres`):** Organizes and displays rooms by their type (Simple, Double, Suite).

### 2. Client Management (`Gerer les clients`)
- **Add a Client (`Ajouter un client`):** Allows registering new clients with a unique ID, name, and phone number.
- **Modify a Client (`Modifier un client`):** Enables updating the name and phone number of an existing client.
- **Delete a Client (`Supprimer un client`):** Removes a client from the system, but only if they do not have any active reservations.
- **Consult Clients (`Consulter les clients`):** Displays a list of all registered clients with their ID, name, and phone number.

### 3. Reservation Management (`Gerer les reservations`)
- **Create a Reservation (`Creer une reservation`):** Facilitates booking a room for a client. It requires a unique reservation ID, an existing client ID, and an available room number. The selected room is then marked as occupied.
- **Delete a Reservation (`Supprimer une reservation`):** Cancels an existing reservation, identified by its ID, and marks the associated room as free again.
- **Consult Reservations (`Consulter les reservations`):** Displays details of all current reservations, including reservation ID, client ID, room number, and reservation dates.

### 4. Generate Invoice (`Generer une facture`)
- **Generate Invoice (`Generer une facture`):** Produces a basic invoice for a specified reservation ID. It shows client details, room information (number, type, price), and the total cost (currently just the room price).

## Technical Details

The program uses dynamic memory allocation to manage lists of `Chambre` (rooms), `Client` (clients), and `Reservation` (reservations). It's a console-based application driven by user input.

## Installation
To compile and run this project, you will need a C compiler (like GCC).

1.  **Compile the source code:**
    ```bash
    gcc code.c -o reservation
    ```
2.  **Run the executable:**
    ```bash
    ./reservation
    ```

## Usage
Follow the on-screen menu prompts to navigate through the different functionalities (room management, client management, reservation management, and invoice generation).

## Contributing
Please refer to the project's contributing guidelines for more information.