
# Inventory Management System

A command-line Inventory Management System developed using C programming.

The application allows users to manage products, monitor stock levels, record sales, and calculate inventory value.

## Features

- Add new products
- View all available products
- Search products by ID
- Update product information
- Delete products
- Record stock sales
- Automatically deduct sold quantities
- Calculate total inventory value
- Persistent file storage
- Input validation and error handling

## Technologies Used

- C Programming Language
- GCC Compiler
- File Handling
- Structures and Arrays
- Git and GitHub

## Installation

Clone the repository:

```bash
git clone https://github.com/YOUR_GITHUB_USERNAME/REPOSITORY_NAME.git
```

Navigate into the project directory:

```bash
cd REPOSITORY_NAME
```

Compile the program:

```bash
gcc main.c -o inventory.exe -lm
```

Run the application on Windows:

```powershell
.\inventory.exe
```

## Menu Options

| Option | Function |
|---|---|
| 1 | Add Product |
| 2 | View All Products |
| 3 | Search Product |
| 4 | Update Product |
| 5 | Delete Product |
| 6 | Record Stock Sale |
| 7 | Calculate Inventory Value |
| 0 | Exit |

## Data Storage

Product information is stored in a binary file named `inventory.dat`.

The application automatically loads saved records when it starts and saves changes when products are added, updated, deleted, or sold.

## Project Structure

```text
InventoryManagementSystem/
│
├── main.c
├── README.md
├── .gitignore
└── inventory.dat
```

Note: `inventory.dat` is generated locally and excluded from Git.

## Future Improvements

- Graphical user interface
- User authentication
- Sales transaction history
- Database integration
- Product categories
- Low-stock notifications

## Author

Mohamed Idris
idrismohammed516@gmail.com

## License

This project is open-source and available for educational purposes.
