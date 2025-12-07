#include <iostream>
#include <string>
#include <limits>
#include "ImageGallery.h"

using namespace std;

// Color codes
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pause() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void displayWelcome() {
    cout << CYAN << BOLD;
    cout << "\n";
    cout << "╔═══════════════════════════════════════════════════════════════╗\n";
    cout << "║                                                               ║\n";
    cout << "║           📸 IMAGE GALLERY SIMULATION 📸                      ║\n";
    cout << "║                                                               ║\n";
    cout << "║        Using Doubly Linked List Data Structure               ║\n";
    cout << "║                                                               ║\n";
    cout << "║  Navigate through images with FORWARD and BACKWARD buttons   ║\n";
    cout << "║                                                               ║\n";
    cout << "╚═══════════════════════════════════════════════════════════════╝\n";
    cout << RESET;
}

void loadSampleImages(ImageGallery& gallery) {
    cout << YELLOW << "\nLoading sample images into gallery...\n" << RESET;
    
    gallery.addImage("sunset.jpg", "Beautiful Sunset", "Orange sky over ocean", 1920, 1080);
    gallery.addImage("mountains.jpg", "Mountain Range", "Snow-capped peaks", 2560, 1440);
    gallery.addImage("forest.jpg", "Dense Forest", "Green woodland path", 1920, 1200);
    gallery.addImage("city.jpg", "City Skyline", "Downtown at night", 3840, 2160);
    gallery.addImage("beach.jpg", "Tropical Beach", "Palm trees and sand", 1920, 1080);
    gallery.addImage("aurora.jpg", "Northern Lights", "Aurora borealis display", 2560, 1440);
    gallery.addImage("desert.jpg", "Desert Dunes", "Golden sand waves", 1920, 1200);
    gallery.addImage("waterfall.jpg", "Majestic Waterfall", "Cascading water", 1920, 1080);
    
    cout << GREEN << "✓ Loaded " << gallery.getTotalImages() << " images successfully!\n" << RESET;
}

void displayGalleryView(ImageGallery& gallery) {
    clearScreen();
    cout << CYAN << BOLD << "\n═══════════════ 📸 IMAGE GALLERY ═══════════════\n" << RESET;
    
    if (gallery.isEmpty()) {
        cout << RED << "\nGallery is empty! Please add images first.\n" << RESET;
        return;
    }
    
    gallery.displayCurrentImage();
    gallery.displayImageInfo();
    gallery.displayNavigation();
}

void navigationMode(ImageGallery& gallery) {
    if (gallery.isEmpty()) {
        cout << RED << "\nGallery is empty! Please load sample images first.\n" << RESET;
        pause();
        return;
    }
    
    while (true) {
        displayGalleryView(gallery);
        
        cout << YELLOW << "\n╔════════════ NAVIGATION CONTROLS ════════════╗\n";
        cout << "║                                             ║\n";
        cout << "║  N - Next Image          P - Previous      ║\n";
        cout << "║  F - First Image         L - Last Image    ║\n";
        cout << "║  G - Go to Position      I - Image Info    ║\n";
        cout << "║  A - Show All Images     B - Back to Menu  ║\n";
        cout << "║                                             ║\n";
        cout << "╚═════════════════════════════════════════════╝\n" << RESET;
        cout << "Enter choice: ";
        
        char choice;
        cin >> choice;
        choice = toupper(choice);
        
        switch (choice) {
            case 'N':
                if (gallery.goToNext()) {
                    cout << GREEN << "✓ Moved to next image\n" << RESET;
                } else {
                    cout << RED << "✗ Already at last image\n" << RESET;
                }
                pause();
                break;
                
            case 'P':
                if (gallery.goToPrevious()) {
                    cout << GREEN << "✓ Moved to previous image\n" << RESET;
                } else {
                    cout << RED << "✗ Already at first image\n" << RESET;
                }
                pause();
                break;
                
            case 'F':
                gallery.goToFirst();
                cout << GREEN << "✓ Moved to first image\n" << RESET;
                pause();
                break;
                
            case 'L':
                gallery.goToLast();
                cout << GREEN << "✓ Moved to last image\n" << RESET;
                pause();
                break;
                
            case 'G': {
                int pos;
                cout << "Enter position (1-" << gallery.getTotalImages() << "): ";
                cin >> pos;
                if (gallery.goToPosition(pos - 1)) {
                    cout << GREEN << "✓ Moved to image " << pos << "\n" << RESET;
                } else {
                    cout << RED << "✗ Invalid position\n" << RESET;
                }
                pause();
                break;
            }
                
            case 'I':
                clearScreen();
                gallery.displayImageInfo();
                pause();
                break;
                
            case 'A':
                clearScreen();
                gallery.displayAllImages();
                pause();
                break;
                
            case 'B':
                return;
                
            default:
                cout << RED << "Invalid choice!\n" << RESET;
                pause();
        }
    }
}

void manageGallery(ImageGallery& gallery) {
    while (true) {
        clearScreen();
        cout << MAGENTA << BOLD << "\n═══════════════ 🖼️  MANAGE GALLERY ═══════════════\n" << RESET;
        
        cout << YELLOW << "\n1. Add New Image\n";
        cout << "2. Remove Current Image\n";
        cout << "3. Clear Gallery\n";
        cout << "4. Show All Images\n";
        cout << "5. Load Sample Images\n";
        cout << "0. Back to Main Menu\n" << RESET;
        cout << "\nTotal Images: " << GREEN << gallery.getTotalImages() << RESET << "\n";
        cout << "Enter choice: ";
        
        int choice;
        cin >> choice;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << RED << "Invalid input!\n" << RESET;
            pause();
            continue;
        }
        
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: {
                string filename, title, description;
                int width, height;
                
                cout << "\nEnter image filename: ";
                getline(cin, filename);
                cout << "Enter image title: ";
                getline(cin, title);
                cout << "Enter description: ";
                getline(cin, description);
                cout << "Enter width (pixels): ";
                cin >> width;
                cout << "Enter height (pixels): ";
                cin >> height;
                
                gallery.addImage(filename, title, description, width, height);
                cout << GREEN << "✓ Image added successfully!\n" << RESET;
                pause();
                break;
            }
            
            case 2:
                if (!gallery.isEmpty()) {
                    gallery.removeCurrentImage();
                    cout << GREEN << "✓ Image removed successfully!\n" << RESET;
                } else {
                    cout << RED << "✗ Gallery is empty!\n" << RESET;
                }
                pause();
                break;
                
            case 3: {
                cout << RED << "Are you sure you want to clear the gallery? (y/n): " << RESET;
                char confirm;
                cin >> confirm;
                if (tolower(confirm) == 'y') {
                    gallery.clearGallery();
                    cout << GREEN << "✓ Gallery cleared!\n" << RESET;
                } else {
                    cout << "Cancelled.\n";
                }
                pause();
                break;
            }
            
            case 4:
                clearScreen();
                gallery.displayAllImages();
                pause();
                break;
                
            case 5:
                gallery.clearGallery();
                loadSampleImages(gallery);
                pause();
                break;
                
            case 0:
                return;
                
            default:
                cout << RED << "Invalid choice!\n" << RESET;
                pause();
        }
    }
}

void demonstrateDoublyLinkedList() {
    clearScreen();
    cout << CYAN << BOLD << "\n═══════ 🔗 DOUBLY LINKED LIST CONCEPT ═══════\n" << RESET;
    
    cout << "\nA Doubly Linked List allows bidirectional traversal:\n\n";
    
    cout << "Structure of each node:\n";
    cout << "┌──────────────────────────────────┐\n";
    cout << "│  prev  │  IMAGE DATA  │  next   │\n";
    cout << "└────┬───┴──────────────┴───┬──────┘\n";
    cout << "     │                      │\n";
    cout << "     ▼                      ▼\n";
    cout << "Previous Node          Next Node\n\n";
    
    cout << "Gallery structure:\n";
    cout << "HEAD → [Image1] ⇄ [Image2] ⇄ [Image3] ⇄ [Image4] ← TAIL\n";
    cout << "                    ▲\n";
    cout << "                 CURRENT\n\n";
    
    cout << GREEN << "Benefits for Image Gallery:\n" << RESET;
    cout << "✓ Navigate forward (NEXT) - O(1)\n";
    cout << "✓ Navigate backward (PREVIOUS) - O(1)\n";
    cout << "✓ Insert new images - O(1) at ends\n";
    cout << "✓ Remove images - O(1) when at current\n";
    cout << "✓ Memory efficient - dynamic allocation\n";
    
    pause();
}

void showStatistics(ImageGallery& gallery) {
    clearScreen();
    cout << CYAN << BOLD << "\n═══════════ 📊 GALLERY STATISTICS ═══════════\n" << RESET;
    
    cout << "\nTotal Images: " << GREEN << gallery.getTotalImages() << RESET << "\n";
    
    if (!gallery.isEmpty()) {
        cout << "Current Position: " << GREEN << (gallery.getCurrentPosition() + 1) << RESET << "\n";
        cout << "Current Image: " << GREEN << gallery.getCurrentImage()->title << RESET << "\n";
        
        bool hasNext = gallery.getCurrentImage()->next != nullptr;
        bool hasPrev = gallery.getCurrentImage()->prev != nullptr;
        
        cout << "\nNavigation Status:\n";
        cout << "  Can go PREVIOUS: " << (hasPrev ? GREEN "Yes" : RED "No") << RESET << "\n";
        cout << "  Can go NEXT: " << (hasNext ? GREEN "Yes" : RED "No") << RESET << "\n";
    } else {
        cout << RED << "\nGallery is empty.\n" << RESET;
    }
    
    pause();
}

int main() {
    ImageGallery gallery;
    
    displayWelcome();
    pause();
    
    // Load sample images by default
    loadSampleImages(gallery);
    pause();
    
    while (true) {
        clearScreen();
        cout << CYAN << BOLD;
        cout << "\n╔═══════════════════════════════════════════════════╗\n";
        cout << "║                                                   ║\n";
        cout << "║        📸 IMAGE GALLERY - MAIN MENU 📸           ║\n";
        cout << "║                                                   ║\n";
        cout << "╚═══════════════════════════════════════════════════╝\n";
        cout << RESET;
        
        cout << YELLOW << "\n1. 🖼️  View Gallery (Navigation Mode)\n";
        cout << "2. ⚙️  Manage Gallery (Add/Remove Images)\n";
        cout << "3. 🔗 Learn About Doubly Linked List\n";
        cout << "4. 📊 View Statistics\n";
        cout << "0. 🚪 Exit\n" << RESET;
        
        cout << "\nImages in gallery: " << GREEN << gallery.getTotalImages() << RESET << "\n";
        cout << "Enter choice: ";
        
        int choice;
        cin >> choice;
        
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << RED << "Invalid input!\n" << RESET;
            pause();
            continue;
        }
        
        switch (choice) {
            case 1:
                navigationMode(gallery);
                break;
                
            case 2:
                manageGallery(gallery);
                break;
                
            case 3:
                demonstrateDoublyLinkedList();
                break;
                
            case 4:
                showStatistics(gallery);
                break;
                
            case 0:
                clearScreen();
                cout << GREEN << BOLD;
                cout << "\n╔═══════════════════════════════════════════╗\n";
                cout << "║                                           ║\n";
                cout << "║   Thank you for using Image Gallery!     ║\n";
                cout << "║                                           ║\n";
                cout << "╚═══════════════════════════════════════════╝\n";
                cout << RESET << "\n";
                return 0;
                
            default:
                cout << RED << "Invalid choice!\n" << RESET;
                pause();
        }
    }
    
    return 0;
}
