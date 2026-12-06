// Muhammad Faiz Bhatti BSCS26106


#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.

void set_pixel(Picture &img , int x, int y, int r, int g, int b){

    img.pic[y][x][0] = r;
    img.pic[y][x][1] = g;
    img.pic[y][x][2] = b;

}

int load_bmp( Picture &img, char filename[]){

        ifstream inputfile(filename, ios::binary);
        if(!inputfile){
            cout << "Error opening input file!" << endl;
            return 0;
        }

        unsigned char header[54];

        inputfile.read((char*)header, 54);

        if (header[0] != 'B' || header[1] != 'M')
        {
            cout << "Invalid BMP file" << endl;
            return 0;
        }

        // Extract width and height

        
        img.W=0;
        img.H=0;
        int w3, w2, w1, w0;
        int h3, h2, h1, h0;

        w3 = (unsigned char)header[18];
        w2 = (unsigned char)header[19];
        w1 = (unsigned char)header[20];
        w0 = (unsigned char)header[21];

        img.W = w3 + w2 * 256 + w1 * 65536 + w0 * 16777216;

        cout << "The Width is: " << img.W;
        cout << endl;

        h3 = (unsigned char)header[22];
        h2 = (unsigned char)header[23];
        h1 = (unsigned char)header[24];
        h0 = (unsigned char)header[25];

        img.H = h3 + h2 * 256 + h1 * 65536 + h0 * 16777216;

        cout << "The Height is: " << img.H << endl;

        // Calculate row padding

        int b_p_p_2 = (unsigned char)header[28];
        int b_p_p_1 = (unsigned char)header[29];
        int bits_per_pixel = b_p_p_2 + b_p_p_1 * 256;

        int pd3 = (unsigned char)header[10];
        int pd2 = (unsigned char)header[11];
        int pd1 = (unsigned char)header[12];
        int pd0 = (unsigned char)header[13];

        int pixel_data = pd3 + pd2 * 256 + pd1 * 65536 + pd0 * 16777216;
        //cout << "Pixel Data Starts at: " << pixel_data << endl;

        int bytes_per_pixel = bits_per_pixel / 8;
        int row_size = img.W * bytes_per_pixel;

        int padding = (4 - (row_size % 4)) % 4;
        cout << "Row Padding: " << padding << endl;

        
        // Read pixel data

        if (pixel_data != 54)
        {
            cout << "Unsupported BMP format!" << endl;
            return 0;
        }
        if (bits_per_pixel != 24)
        {
            cout << "Unsupported bits per pixel!" << endl;
            return 0;
        }

        unsigned char pixel[3];
        char padding_bytes[3];

        int r, c;

        r = img.H - 1;

        while (r >= 0)
        {
            c = 0;

            while (c < img.W)
            {
                inputfile.read((char*)pixel, 3);

                img.pic[r][c][0] = pixel[2];
                img.pic[r][c][1] = pixel[1];
                img.pic[r][c][2] = pixel[0];

                c++;
            }

            inputfile.read(padding_bytes, padding);

            r--;
        }
            

        // Store pixels in img.pic
        
        return 1;



}

void set_pixel_gray(Picture &img){

    int r=0;
    int c=0;

    r=0;
    while(r < img.H)
        {
            c=0;
            while(c < img.W)
            {
                int gray = (img.pic[r][c][0] + img.pic[r][c][1] + img.pic[r][c][2]) / 3;
                
                set_pixel(img, c, r, gray, gray, gray);
                c++;
            }
            r++;
        }
}

void set_pixel_red(Picture &img){

    int r,c;

    r=0;
    while(r < img.H)
        {
            c=0;
            while(c < img.W)
            {
                int v = img.pic[r][c][0] + 80;

                if (v > 255)
                {
                    v = 255;
                }

                img.pic[r][c][0] = v;
                c++;
            }
            r++;
        }

}

void tint(Picture &img, int red, int green, int blue, int strength)
{
    int r, c;

    r = 0;

    while (r < img.H)
    {
        c = 0;

        while (c < img.W)
        {
            int new_r = (img.pic[r][c][0] * (100 - strength) + red * strength) / 100;

            int new_g = (img.pic[r][c][1] * (100 - strength) + green * strength) / 100;

            int new_b = (img.pic[r][c][2] * (100 - strength) + blue * strength) / 100;

            set_pixel(img, c, r, new_r, new_g, new_b);

            c++;
        }

        r++;
    }
}


int main() {

    img.W = 1900;
    img.H = 700;

    int choice;

    cout << "1. Create a blank canvas" << endl;
    cout << "2. Load a BMP image" << endl;
    cout << "Enter your choice: ";
    cin >> choice;


   if(choice==1){

        int y = 0;
        while (y < img.H) {
            int x = 0;
            while (x < img.W) {

                set_pixel(img,x,y,255,255,255);
                x++;
            }
            y++;
        }

        
    }
    else if(choice==2){

        char filename[100];
        cout << "Enter filename: ";
        cin >> filename;

        load_bmp(img, filename);
        if (load_bmp(img, filename) == 0)
        {
            return 1;
        }

        cout << "BMP file loaded" << endl;

        

    }

    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";
    int brush_r = 0;
    int brush_g = 0;
    int brush_b = 0;

    int tint_strength = 30;

        while (display(img, 60)) {

            if (is_key_pressed(265))
            {
                tint_strength += 5;

                if (tint_strength > 100)
                {
                    tint_strength = 100;
                }

                cout << "Tint Strength: " << tint_strength << "%" << endl;
            }

            if (is_key_pressed(264))
            {
                tint_strength -= 5;

                if (tint_strength < 0)
                {
                    tint_strength = 0;
                }

                cout << "Tint Strength: " << tint_strength << "%" << endl;
            }



            // is_key_pressed: true only ONCE per key press
            if (is_key_pressed('Q')) {
                close_display();   // display() returns false next time, so the loop ends
            }
            if (is_key_pressed('1'))
            {
                brush_r = 0;
                brush_g = 0;
                brush_b = 0;
            }
            else if (is_key_pressed('2'))
            {
                brush_r = 255;
                brush_g = 0;
                brush_b = 0;
            }
            else if (is_key_pressed('3'))
            {
                brush_r = 0;
                brush_g = 255;
                brush_b = 0;
            }
            else if(is_key_pressed('4')){

                brush_r = 0;
                brush_g = 0;
                brush_b = 255;

            }
            else if(is_key_pressed('5')){
                
                set_pixel_gray(img);

            }
            else if(is_key_pressed('6')){
                
                set_pixel_red(img);

            }
            else if(is_key_pressed('T')){
        
                tint(img, brush_r, brush_g, brush_b, tint_strength);


            }

            // is_mouse_left_pressed: true only in the one frame the button goes down
            if (is_mouse_left_pressed()) {
                Position pos = get_mouse_pos();
                cout << "Clicked at " << pos.x << ", " << pos.y
                    << " after " << get_time() << " seconds\n";
            }

            // is_mouse_left_down: true in EVERY frame while the button is held
            if (is_mouse_left_down()) {
                Position pos = get_mouse_pos();

                // 5x5 patch (25 pixels around cursor), clamped to image bounds
                int dy = -2;
                while (dy <= 2) {
                    int dx = -2;
                    while (dx <= 2) {
                        int px = pos.x + dx;
                        int py = pos.y + dy;
                        if (px >= 0 && px < img.W && py >= 0 && py < img.H) {

                            set_pixel(img,px,py,brush_r,brush_g,brush_b);
                        }
                        dx++;
                    }
                    dy++;
                }
            }
        }

        return 0;

}


/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/