#ifndef IMAGE_GALLERY_H
#define IMAGE_GALLERY_H

#include <string>
#include <iostream>

// Node structure for image
struct ImageNode {
    std::string filename;
    std::string title;
    std::string description;
    int width;
    int height;
    ImageNode* prev;
    ImageNode* next;
    
    ImageNode(const std::string& fname, const std::string& t, const std::string& desc, int w, int h)
        : filename(fname), title(t), description(desc), width(w), height(h), prev(nullptr), next(nullptr) {}
};

// Image Gallery class using doubly linked list
class ImageGallery {
private:
    ImageNode* head;
    ImageNode* tail;
    ImageNode* current;
    int totalImages;
    
public:
    ImageGallery();
    ~ImageGallery();
    
    // Gallery operations
    void addImage(const std::string& filename, const std::string& title, 
                  const std::string& description, int width, int height);
    void removeCurrentImage();
    void clearGallery();
    
    // Navigation
    bool goToNext();
    bool goToPrevious();
    bool goToFirst();
    bool goToLast();
    bool goToPosition(int position);
    
    // Display
    void displayCurrentImage() const;
    void displayAllImages() const;
    void displayImageInfo() const;
    void displayNavigation() const;
    
    // Getters
    ImageNode* getCurrentImage() const { return current; }
    int getTotalImages() const { return totalImages; }
    int getCurrentPosition() const;
    bool isEmpty() const { return totalImages == 0; }
};

#endif // IMAGE_GALLERY_H
