# Address Book in C  

This is a simple **Address Book** project implemented in **C**. It allows users to add, view, search, update, and delete contacts. The project is modularized with separate source and header files.  

## 📌 Features  
- Add new contacts (name, phone, email, etc.)  
- Display all contacts  
- Search for a contact by name or phone number  
- Update existing contacts  
- Delete contacts  
- Store contacts persistently in a text file (`contacts.txt`)  

## 📂 Project Structure  
```
AddressBook/
├── main.c          # Entry point of the program
├── contact.c       # Contact-related functions
├── contact.h       # Contact structure and function prototypes
├── file.c          # File handling functions
├── file.h          # File handling function prototypes
├── contacts.txt    # Data file for saving contacts
└── a.out           # Compiled output (not required in repo)
```

## 🛠️ Compilation & Execution  
1. Navigate to the project folder:  
   ```bash
   cd AddressBook
   ```

2. Compile the project:  
   ```bash
   gcc main.c contact.c file.c -o addressbook
   ```

3. Run the program:  
   ```bash
   ./addressbook
   ```

## 🔮 Future Improvements  
- Sorting contacts alphabetically  
- Export/import contacts as CSV  
- Add password protection  

## 📜 License  
This project is created for learning purposes. You are free to use and modify it.  
