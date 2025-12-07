#include "ImageGallery.h"
#include <iomanip>

ImageGallery::ImageGallery() : head(nullptr), tail(nullptr), current(nullptr), totalImages(0) {}

ImageGallery::~ImageGallery() {
    clearGallery();
}

void ImageGallery::addImage(const std::string& filename, const std::string& title,
                            const std::string& description, int width, int height) {
    ImageNode* newImage = new ImageNode(filename, title, description, width, height);
    
    if (isEmpty()) {
        head = tail = current = newImage;
    } else {
        tail->next = newImage;
        newImage->prev = tail;
        tail = newImage;
    }
    
    totalImages++;
}

void ImageGallery::removeCurrentImage() {
    if (isEmpty() || current == nullptr) {
        return;
    }
    
    ImageNode* toDelete = current;
    
    if (totalImages == 1) {
        head = tail = current = nullptr;
    } else if (current == head) {
        head = head->next;
        head->prev = nullptr;
        current = head;
    } else if (current == tail) {
        tail = tail->prev;
        tail->next = nullptr;
        current = tail;
    } else {
        current->prev->next = current->next;
        current->next->prev = current->prev;
        current = current->next;
    }
    
    delete toDelete;
    totalImages--;
}

void ImageGallery::clearGallery() {
    while (!isEmpty()) {
        ImageNode* temp = head;
        head = head->next;
        delete temp;
        totalImages--;
    }
    head = tail = current = nullptr;
}

bool ImageGallery::goToNext() {
    if (isEmpty() || current == nullptr || current->next == nullptr) {
        return false;
    }
    current = current->next;
    return true;
}

bool ImageGallery::goToPrevious() {
    if (isEmpty() || current == nullptr || current->prev == nullptr) {
        return false;
    }
    current = current->prev;
    return true;
}

bool ImageGallery::goToFirst() {
    if (isEmpty()) {
        return false;
    }
    current = head;
    return true;
}

bool ImageGallery::goToLast() {
    if (isEmpty()) {
        return false;
    }
    current = tail;
    return true;
}

bool ImageGallery::goToPosition(int position) {
    if (isEmpty() || position < 0 || position >= totalImages) {
        return false;
    }
    
    ImageNode* temp = head;
    for (int i = 0; i < position; i++) {
        temp = temp->next;
    }
    
    current = temp;
    return true;
}

void ImageGallery::displayCurrentImage() const {
    if (isEmpty() || current == nullptr) {
        std::cout << "\n╔══════════════════════════════════════════════════════════╗\n";
        std::cout << "║                                                          ║\n";
        std::cout << "║                 NO IMAGE TO DISPLAY                      ║\n";
        std::cout << "║                                                          ║\n";
        std::cout << "╚══════════════════════════════════════════════════════════╝\n";
        return;
    }
    
    int boxWidth = 60;
    std::cout << "\n╔══════════════════════════════════════════════════════════╗\n";
    std::cout << "║                                                          ║\n";
    
    // Display filename as ASCII art border
    std::cout << "║  ┌────────────────────────────────────────────────────┐  ║\n";
    std::cout << "║  │                                                    │  ║\n";
    std::cout << "║  │                                                    │  ║\n";
    std::cout << "║  │               [  IMAGE PREVIEW  ]                 │  ║\n";
    std::cout << "║  │                                                    │  ║\n";
    std::cout << "║  │         " << std::setw(35) << std::left << current->filename << "         │  ║\n";
    std::cout << "║  │                                                    │  ║\n";
    std::cout << "║  │            Size: " << current->width << " x " << current->height << " pixels               │  ║\n";
    std::cout << "║  │                                                    │  ║\n";
    std::cout << "║  │                                                    │  ║\n";
    std::cout << "║  └────────────────────────────────────────────────────┘  ║\n";
    std::cout << "║                                                          ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════╝\n";
}

void ImageGallery::displayImageInfo() const {
    if (isEmpty() || current == nullptr) {
        std::cout << "\nNo image loaded.\n";
        return;
    }
    
    std::cout << "\n┌─────────────────── IMAGE INFO ───────────────────┐\n";
    std::cout << "│ Title:       " << std::setw(35) << std::left << current->title << "│\n";
    std::cout << "│ Filename:    " << std::setw(35) << std::left << current->filename << "│\n";
    std::cout << "│ Description: " << std::setw(35) << std::left << current->description << "│\n";
    std::cout << "│ Dimensions:  " << current->width << " x " << current->height << " pixels" 
              << std::setw(35 - std::to_string(current->width).length() - std::to_string(current->height).length() - 19) << " " << "│\n";
    std::cout << "│ Position:    " << (getCurrentPosition() + 1) << " of " << totalImages 
              << std::setw(35 - std::to_string(getCurrentPosition() + 1).length() - std::to_string(totalImages).length() - 4) << " " << "│\n";
    std::cout << "└──────────────────────────────────────────────────┘\n";
}

void ImageGallery::displayNavigation() const {
    if (isEmpty()) {
        return;
    }
    
    int currentPos = getCurrentPosition();
    
    std::cout << "\n┌──────────────── NAVIGATION ────────────────┐\n";
    std::cout << "│                                            │\n";
    std::cout << "│    ";
    
    // Previous button
    if (current->prev != nullptr) {
        std::cout << "[ ◄ PREV ]";
    } else {
        std::cout << "[   ---  ]";
    }
    
    std::cout << "  " << (currentPos + 1) << "/" << totalImages << "  ";
    
    // Next button
    if (current->next != nullptr) {
        std::cout << "[ NEXT ► ]";
    } else {
        std::cout << "[  ---  ]";
    }
    
    std::cout << "    │\n";
    std::cout << "│                                            │\n";
    std::cout << "└────────────────────────────────────────────┘\n";
}

void ImageGallery::displayAllImages() const {
    if (isEmpty()) {
        std::cout << "\nGallery is empty.\n";
        return;
    }
    
    std::cout << "\n╔═══════════════════ ALL IMAGES ═══════════════════╗\n";
    std::cout << "║                                                  ║\n";
    
    ImageNode* temp = head;
    int position = 0;
    
    while (temp != nullptr) {
        std::string marker = (temp == current) ? "→" : " ";
        std::cout << "║ " << marker << " [" << (position + 1) << "] " 
                  << std::setw(30) << std::left << temp->title;
        
        if (position < 9) std::cout << " ";
        std::cout << "║\n";
        
        temp = temp->next;
        position++;
    }
    
    std::cout << "║                                                  ║\n";
    std::cout << "╚══════════════════════════════════════════════════╝\n";
}

int ImageGallery::getCurrentPosition() const {
    if (isEmpty() || current == nullptr) {
        return -1;
    }
    
    ImageNode* temp = head;
    int position = 0;
    
    while (temp != nullptr && temp != current) {
        temp = temp->next;
        position++;
    }
    
    return position;
}
