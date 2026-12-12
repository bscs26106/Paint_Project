#include "raylib.h"
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

Picture img; // You can load any bmp image into this Picture struct and display() will show it in a window.

Picture screen; // Screen

Picture copy_img; // Temp pic for eraser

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

void draw_line(Picture &img, int startX,int startY, int endX, int endY, int red, int green, int blue){

    int jump=0;
    float jumpX;
    float jumpY;

    int dx = endX-startX;
    int dy = endY-startY;

    if(abs(dx)>abs(dy)){
        jump=abs(dx);
    }
    else{
        jump=abs(dy);
    }

    if(jump==0){
        if ((startX >= 0 && startX < img.W) && (startY >= 0 && startY < img.H))
        {
            set_pixel(img, startX, startY, red, green, blue);
        }
        return;
    }

    jumpX=(float)dx/jump;
    jumpY=(float)dy/jump;

    float x,y;
    x=startX;
    y=startY;
    int i=0;

    while (i <= jump)
    {
        int px = round(x);
        int py = round(y);

        if ((px >= 0 && px < img.W) && (py >= 0 && py < img.H))
        {
            set_pixel(img, px, py, red, green, blue);
        }

        x = x + jumpX;
        y = y + jumpY;

        i++;
    }

}

void draw_rectangle(Picture &img, int startX,int startY, int endX, int endY, int red, int green, int blue){

    draw_line(img,startX,startY,endX,startY,red,green,blue);

    draw_line(img,endX,startY,endX,endY,red,green,blue);

    draw_line(img,endX,endY,startX,endY,red,green,blue);

    draw_line(img,startX,endY,startX,startY,red,green,blue);

}

void draw_trianlge(Picture &img, int startX,int startY, int endX, int endY, int red, int green, int blue){

    draw_line(img, startX, endY, endX, endY, red, green, blue);

    draw_line(img, ((startX+endX)/2), startY, startX, endY, red, green, blue);

    draw_line(img, ((startX+endX)/2), startY, endX, endY, red, green, blue);

}

void draw_circle(Picture &img, int startX,int startY, int endX, int endY, int red, int green, int blue){

    float radius;

    int dx= abs(endX-startX);
    int dy=abs(endY-startY);



    radius = sqrt(dx*dx+dy*dy);

    float angle = 0;

    while (angle <= 360)
    {
        float radians = angle * 3.14159265 / 180;

        int x = round(startX + radius * cos(radians));
        int y = round(startY + radius * sin(radians));

        if ((x >= 0 && x < img.W) && (y >= 0 && y < img.H))
        {
            set_pixel(img, x, y, red, green, blue);
        }

        angle=angle+0.05;
    }



}

void draw_arc(Picture &img, int startX,int startY, int endX, int endY, int red, int green, int blue){

    float radius;

    int dx= abs(endX-startX);
    int dy=abs(endY-startY);

    radius = sqrt(dx*dx+dy*dy);

    float angle = 0;

    while (angle <= 180)
    {
        float radians = angle * 3.14159265 / 180;

        int x = round(startX + radius * cos(radians));
        int y = round(startY + radius * sin(radians));

        if ((x >= 0 && x < img.W) && (y >= 0 && y < img.H))
        {
            set_pixel(img, x, y, red, green, blue);
        }

        angle=angle+0.05;
    }

}



void draw_label(Picture &screen, int width, int height, Color background, const char *text, int textX, int textY, int fontSize, Color textColor, int screenX, int screenY, int &r, int &c)
{
    Image label = GenImageColor(width, height, background);

    ImageDrawText(&label, text, textX, textY, fontSize, textColor);

    r = 0;

    while (r < label.height)
    {
        c = 0;

        while (c < label.width)
        {
            Color pixel = GetImageColor(label, c, r);

            if((pixel.a != 0) && (c + screenX >= 0) && (c + screenX < screen.W) && (r + screenY >= 0) && ( r + screenY < screen.H))
                {
                    set_pixel(screen, c + screenX, r + screenY, pixel.r, pixel.g, pixel.b);
                }
            c++;
        }

        r++;
    }

    UnloadImage(label);
}


void scale(Picture &img, int percentage){

    int NewW = img.W * percentage/100;
    int NewH = img.H * percentage/100;

    static Picture temp;

    temp.W=NewW;
    temp.H=NewH;

    int y=0;

    while(y<NewH){
        int oldy=y*img.H/NewH;
        int x=0;
        while(x<NewW){
            int oldx=x*img.W/NewW;
            temp.pic[y][x][0]=img.pic[oldy][oldx][0];
            temp.pic[y][x][1]=img.pic[oldy][oldx][1];
            temp.pic[y][x][2]=img.pic[oldy][oldx][2];
            x++;;
        }
        y++;
    }

    img=temp;


}

void stretch(Picture &img, int percentage, int mode){

    static Picture temp;

    if(mode==1){ // stretch horizontal;

         int NewW = img.W * percentage/100;
         temp.W=NewW;
         temp.H=img.H;
         int y=0;

    while(y<img.H){
       
        int x=0;
        
        while(x<NewW){
            int oldx=x*img.W/NewW;
            temp.pic[y][x][0]=img.pic[y][oldx][0];
            temp.pic[y][x][1]=img.pic[y][oldx][1];
            temp.pic[y][x][2]=img.pic[y][oldx][2];
            x++;;
        }
        y++;
    }

    img=temp;

    }
    else if(mode==2){ // stretch vertiacl

         int NewH = img.H * percentage/100;
         temp.W=img.W;
         temp.H=NewH;
         int y=0;

        while(y<NewH){
            int oldy=y*img.H/NewH;  
            int x=0;
            while(x<img.W){
                
                temp.pic[y][x][0]=img.pic[oldy][x][0];
                temp.pic[y][x][1]=img.pic[oldy][x][1];
                temp.pic[y][x][2]=img.pic[oldy][x][2];
                x++;;
            }
            y++;
        }

    img=temp;

    }

}


void crop(Picture &img, int x1, int x2, int y1, int y2){

    int NewH= abs(y2-y1);

    int NewW = abs(x2-x1);

    static Picture temp;

    temp.W=NewW;
    temp.H=NewH;

    int startX;
    int startY;

    if(x1 < x2){
        startX = x1;
    }
    else{
        startX = x2;
    }

    if(y1 < y2){
        startY = y1;
    }
    else{
        startY = y2;
    }
    
   

    int i,j;
    i=j=0;

    while(i<NewH){
        int oldy = i + startY;
        j=0;
        while(j<NewW){
            int oldx = j + startX;

            temp.pic[i][j][0] = img.pic[oldy][oldx][0];
            temp.pic[i][j][1] = img.pic[oldy][oldx][1];
            temp.pic[i][j][2] = img.pic[oldy][oldx][2];

            j++;
        }
        i++;
    }
    img=temp;
}

void mirror(Picture &img, int mode){

    static Picture temp;

    temp.W = img.W;
    temp.H = img.H;

    if(mode != 1 && mode != 2)
    {
        cout << "Invalid mode!" << endl;
        return;
    }

    if(mode==1)
    { 
    int r = 0;


    while(r < img.H){

        int c = 0;

        while(c < img.W){

            int oldx = img.W - 1 - c;

            temp.pic[r][c][0] = img.pic[r][oldx][0];
            temp.pic[r][c][1] = img.pic[r][oldx][1];
            temp.pic[r][c][2] = img.pic[r][oldx][2];

            c++;
        }

        r++;
    }
}
else if(mode==2)
    { 
    int r = 0;


    while(r < img.H){

        int c = 0;
        int oldy = img.H - 1 - r;

        while(c < img.W){

            

            temp.pic[r][c][0] = img.pic[oldy][c][0];
            temp.pic[r][c][1] = img.pic[oldy][c][1];
            temp.pic[r][c][2] = img.pic[oldy][c][2];

            c++;
        }

        r++;
    }
}

    img = temp;
}

int read_number()
{
    char input[100];

    while (true)
    {
        cin.getline(input, 100);

        int i = 0;
        int number = 0;
        bool valid = true;

        if (input[0] == '\0')
        {
            valid = false;
        }

        while (input[i] != '\0')
        {
            if (input[i] >= '0' && input[i] <= '9')
            {
                number = number * 10 + (input[i] - '0');
            }
            else
            {
                valid = false;
                break;
            }

            i++;
        }

        if (valid)
        {
            return number;
        }

        cout << "Invalid input. Enter again: ";
    }
}


void add_border(Picture &img, int thickness, int brush_r, int brush_g, int brush_b){

    int x,y=0;

    if (thickness <= 0 || thickness > img.W / 2 ||
    thickness > img.H / 2)
    {
        cout << "Invalid border thickness!" << endl;
        return;
    }

    //upper part
    y=0;
    while(y<thickness){
        x=0;
        while(x<img.W){
            set_pixel(img,x,y,brush_r,brush_g,brush_b);
            x++;
        }
        y++;
    }

    //lower part
    y=img.H-thickness;
    while(y<img.H){
        x=0;
        while(x<img.W){
            set_pixel(img,x,y,brush_r,brush_g,brush_b);
            x++;
        }
        y++;
    }

    //left part
    y=0;
    while(y<img.H){
        x=0;
        while(x<thickness){
            set_pixel(img,x,y,brush_r,brush_g,brush_b);
            x++;
        }
        y++;
    }

    //right part
    y=0;
    while(y<img.H){
        x=img.W-thickness;
        while(x<img.W){
            set_pixel(img,x,y,brush_r,brush_g,brush_b);
            x++;
        }
        y++;
    }

}


int color_fix(int value){
    if (value < 0)
    {
        return 0;
    }
    else if (value > 255)
    {
        return 255;
    }
    else
    {
        return value;
    }
}


void add_frame(Picture &img, int thickness, int brush_r, int brush_g, int brush_b ){

    int x,y=0;

    if (thickness <= 0 || thickness > img.W / 2 ||
    thickness > img.H / 2)
    {
        cout << "Invalid border thickness!" << endl;
        return;
    }

    //upper part
    y=0;
    while(y<thickness){
        x=thickness;
        while(x<img.W){
            set_pixel(img,x,y,color_fix(brush_r + 70), color_fix(brush_g + 70),color_fix(brush_b + 70));
            x++;
        }
        y++;
    }

    //lower part
    y=img.H-thickness;
    while(y<img.H){
        x=0;
        while(x<(img.W-thickness)){
            set_pixel(img,x,y,color_fix(brush_r - 70), color_fix(brush_g - 70),color_fix(brush_b - 70));
            x++;
        }
        y++;
    }

    //left part
    y=0;
    while(y<(img.H-thickness)){
        x=0;
        while(x<thickness){
            set_pixel(img,x,y,color_fix(brush_r + 40), color_fix(brush_g + 40),color_fix(brush_b + 40));
            x++;
        }
        y++;
    }

    //right part
    y=thickness;
    while(y<img.H){
        x=img.W-thickness;
        while(x<img.W){
            set_pixel(img,x,y,color_fix(brush_r - 40), color_fix(brush_g - 40),color_fix(brush_b - 40));
            x++;
        }
        y++;
    }


}

void Save(Picture& img)
{
    char filename[100];

    cout << "Enter name for the file to be saved with = ";
    cin.width(100);
    cin >> filename;

    if (!cin)
        return;

    ofstream output(filename, ios::binary);

    if (!output)
    {
        cout << "Error: Could not create " << filename << "\n";
        return;
    }

    int row_bytes = img.W * 3;
    int padding = (4 - (row_bytes % 4)) % 4;
    int pixel_data_size = (row_bytes + padding) * img.H;
    int file_size = 54 + pixel_data_size;

    unsigned char header[54] = {0};

    header[0] = 'B';
    header[1] = 'M';

    header[2] = file_size % 256;
    header[3] = (file_size / 256) % 256;
    header[4] = (file_size / 65536) % 256;
    header[5] = (file_size / 16777216) % 256;

    header[10] = 54;

    header[14] = 40;

    header[18] = img.W % 256;
    header[19] = (img.W / 256) % 256;
    header[20] = (img.W / 65536) % 256;
    header[21] = (img.W / 16777216) % 256;

    header[22] = img.H % 256;
    header[23] = (img.H / 256) % 256;
    header[24] = (img.H / 65536) % 256;
    header[25] = (img.H / 16777216) % 256;

    header[26] = 1;

    header[28] = 24;

    header[34] = pixel_data_size % 256;
    header[35] = (pixel_data_size / 256) % 256;
    header[36] = (pixel_data_size / 65536) % 256;
    header[37] = (pixel_data_size / 16777216) % 256;

    output.write((char*)header, 54);

    unsigned char pad[3] = {0, 0, 0};

    int y = img.H - 1;

    while (y >= 0)
    {
        int x = 0;

        while (x < img.W)
        {
            unsigned char color[3];

            color[0] = img.pic[y][x][2]; // Blue
            color[1] = img.pic[y][x][1]; // Green
            color[2] = img.pic[y][x][0]; // Red

            output.write((char*)color, 3);

            x++;
        }

        output.write((char*)pad, padding);

        y--;
    }

    output.close();

    if (!output)
    {
        cout << "Error saving file\n";
        return;
    }

    cout << "File saved successfully\n";
}

int main() {

    img.W = 999;
    img.H = 919;
    
    screen.W=999;
    screen.H=999;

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

    copy_img = img;
    bool eraser=false;

    int y = 0; // Turning Screen Gray so first 80 rows are gray.
    while (y < screen.H) {
        int x = 0;
        while (x < screen.W) {

            if(y>80){
                set_pixel(screen,x,y,165,165,165);
            }
            else if((y>10) && (y<20) && (x>10) && (x<20)){ // red square
                set_pixel(screen,x,y,255,0,0);
            }
            else if((y>25) && (y<35) && (x>10) && (x<20)){ // green square
                set_pixel(screen,x,y,0,255,0);
            }
            else if((y>40) && (y<50) && (x>10) && (x<20)){ // blue square
                set_pixel(screen,x,y,0,0,255);
            }
            else if((y>55) && (y<65) && (x>10) && (x<20)){ // black square
                set_pixel(screen,x,y,0,0,0);
            }
            else if((y>10) && (y<20) && (x>25) && (x<35)){ // white square
                set_pixel(screen,x,y,255,255,255);
            }
            else if((y>25) && (y<35) && (x>25) && (x<35)){ // yellow square
                set_pixel(screen,x,y,255,255,0);
            }
             else if((y>40) && (y<50) && (x>25) && (x<35)){ // orange square
                set_pixel(screen,x,y,255,165,0);
            }
             else if((y>55) && (y<65) && (x>25) && (x<35)){ // purple square
                set_pixel(screen,x,y,128,0,128);
            }
             else if((y>10) && (y<20) && (x>40) && (x<50)){ // pink square
                set_pixel(screen,x,y,255,192,203);
            }
             else if((y>25) && (y<35) && (x>40) && (x<50)){ // brown square
                set_pixel(screen,x,y,137, 81, 41);
            }
            else if((y>40) && (y<50) && (x>40) && (x<50)){ // gray square
                set_pixel(screen,x,y,128,128,128);
            }
            else if((y>55) && (y<65) && (x>40) && (x<50)){ // cyan square
                set_pixel(screen,x,y,0,255,255);
            }
            else if((y>7) && (y<73) && (x>59) && (x<61)){ // black line partition
                set_pixel(screen,x,y,0,0,0);
            }
            else if((y>7) && (y<73) && (x>173) && (x<175)){ // black line partition
                set_pixel(screen,x,y,0,0,0);
            }
            else if((y>7) && (y<73) && (x>311) && (x<313)){ // black line partition
                set_pixel(screen,x,y,0,0,0);
            }
            else if((y>7) && (y<73) && (x>516) && (x<518)){ // black line partition
                set_pixel(screen,x,y,0,0,0);
            }
            else if((y>7) && (y<73) && (x>665) && (x<667)){ // black line partition
                set_pixel(screen,x,y,0,0,0);
            }
            else if((y>7)&&(y<22) && (x>63) && (x <165)){ // white button beneath gray tint
                set_pixel(screen,x,y,255,255,255);
            }
            else{
                set_pixel(screen,x,y,225,225,225);
            }
            x++;
        }
        y++;
    }



    cout << "Hold left mouse: paint | Click: print position | Q: quit\n";
    int brush_r = 0;
    int brush_g = 0;
    int brush_b = 0;

    int r = img.H + 79;
    int c;

    while (r >= 80)
    {
        c = img.W - 1;

        while (c >= 0)
        {
            int red = img.pic[r - 80][c][0];
            int green = img.pic[r - 80][c][1];
            int blue = img.pic[r - 80][c][2];

            set_pixel(screen, c, r, red, green, blue);

            

            c--;
        }

        r--;
    }

    // int r=80;
    // int c;

    // while(r<img.H+80){
    //     c=0;
    //     while(c<img.W){

    //         int red = img.pic[r - 80][c][0];
    //         int green = img.pic[r - 80][c][1];
    //         int blue = img.pic[r - 80][c][2];

    //         set_pixel(screen, c, r, red, green, blue);

    //     }
    //     r++;
    // }



    int tint_strength = 30;
    int brush_size = 1;

    int tool = 0;

    int x1, y1;
    int x2, y2;

    char text_label[500];
    int font_size = 20;

    bool drawing_shape = false;


        while (display(screen, 60)) {

            int r = img.H + 79;
            int c;
            Position point = get_mouse_pos();
            int row = 80;

            while(row < screen.H){

                int col = 0;

                while(col < screen.W){

                    set_pixel(screen, col, row, 165, 165, 165);

                    col++;
                }

                row++;
            }

            while (r >= 80)
            {
                c = img.W - 1;

                while (c >= 0)
                {
                    int red = img.pic[r - 80][c][0];
                    int green = img.pic[r - 80][c][1];
                    int blue = img.pic[r - 80][c][2];

                    set_pixel(screen, c, r, red, green, blue);

                    c--;
                }

                r--;
            }



            draw_label(screen, 100, 22, WHITE, "Gray Tint", 5, 5, 14, BLACK, 68, 5, r, c);

            draw_label(screen, 100, 22, WHITE, "Red Tint", 5, 5, 14, BLACK, 68, 30, r, c);


            draw_label(screen, 100, 22, WHITE, "Custom Tint", 5, 5, 14, BLACK, 68, 55, r, c);

            draw_label(screen, 85, 30, (Color){225,225,225,255}, "Brush Size", 5, 5, 14, BLACK, 197, 5, r, c);

            // First row of Percentages
            
            draw_label(screen, 20, 20, WHITE, "10%", 2, 5, 10, BLACK, 181, 29, r, c);


            draw_label(screen, 20, 20, WHITE, "20%", 2, 5, 10, BLACK, 206, 29, r, c);

            draw_label(screen, 20, 20, WHITE, "30%", 2, 5, 10, BLACK, 231, 29, r, c);

            draw_label(screen, 20, 20, WHITE, "40%", 2, 5, 10, BLACK, 256, 29, r, c);

            draw_label(screen, 21, 20, WHITE, "50%", 2, 5, 10, BLACK, 281, 29, r, c);

            // Second Row of Percentages

            draw_label(screen, 20, 20, WHITE, "60%", 2, 5, 10, BLACK, 181, 53, r, c);


            draw_label(screen, 20, 20, WHITE, "70%", 2, 5, 10, BLACK, 206, 53, r, c);

            draw_label(screen, 20, 20, WHITE, "80%", 2, 5, 10, BLACK, 231, 53, r, c);

            draw_label(screen, 20, 20, WHITE, "90%", 2, 5, 10, BLACK, 256, 53, r, c);

            draw_label(screen, 21, 20, WHITE, "100%", 2, 5, 10, BLACK, 281, 53, r, c);

            draw_label(screen, 65, 30, WHITE, "Eraser", 7, 7, 14, RED, 920, 10, r, c);

            draw_label(screen, 65, 30, WHITE, "Brush", 7, 7, 15, BLUE, 920, 45, r, c);


            draw_label(screen, 76, 25, WHITE, "Rectangle", 7, 7, 12, BLUE, 318, 12, r, c);

            draw_label(screen, 76, 25, WHITE, "Line", 8, 8, 12, BLUE, 318, 43, r, c);

            draw_label(screen, 76, 25, WHITE, "Triangle", 8, 8, 12, BLUE, 400, 43, r, c);

            draw_label(screen, 76, 25, WHITE, "Circle", 8, 8, 12, BLUE, 400, 12, r, c);

            draw_label(screen, 30, 57, WHITE, "Arc", 5, 20, 12, BLUE, 481, 12, r, c);

            
            draw_label(screen, 65, 25, WHITE, "Scale", 13, 7, 12, BLUE, 524, 12, r, c);

            draw_label(screen, 65, 25, WHITE, "Stretch", 10, 7, 12, BLUE, 524, 43, r, c);

            draw_label(screen, 65, 25, WHITE, "Crop", 16, 7, 12, BLUE, 595, 12, r, c);

            draw_label(screen, 65, 25, WHITE, "Mirror", 14, 7, 12, BLUE, 595, 43, r, c);

            draw_label(screen, 65, 25, WHITE, "Text", 14, 7, 12, BLUE, 672, 12, r, c);

            draw_label(screen, 65, 25, WHITE, "Border", 14, 7, 12, BLUE, 672, 43, r, c);

            draw_label(screen, 65, 25, WHITE, "Frame", 14, 7, 12, BLUE, 744, 12, r, c);

            draw_label(screen, 65, 60, WHITE, "Save", 17, 24, 12, BLUE, 850, 12, r, c);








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
            else if(is_key_pressed('A')){
        
                tint(img, brush_r, brush_g, brush_b, tint_strength);

            }
            else if(is_mouse_left_pressed() && (point.x>=10)&&(point.x<=20)&&(point.y>=10)&&(point.y<=20)){
                brush_r = 255;
                brush_g = 0;
                brush_b = 0;
            }
            else if(is_mouse_left_pressed()&&(point.y>25) && (point.y<35) && (point.x>10) && (point.x<20)){
                brush_r = 0;
                brush_g = 255;
                brush_b = 0; // green square
            }
            else if(is_mouse_left_pressed()&&(point.y>40) && (point.y<50) && (point.x>10) && (point.x<20)){ // blue square
                brush_r = 0;
                brush_g = 0;
                brush_b = 255;
            }
            else if(is_mouse_left_pressed()&&(point.y>55) && (point.y<65) && (point.x>10) && (point.x<20)){ // black square
                brush_r = 0;
                brush_g = 0;
                brush_b = 0;
            }
            else if(is_mouse_left_pressed()&&(point.y>10) && (point.y<20) && (point.x>25) && (point.x<35)){ // white square
                brush_r = 255;
                brush_g = 255;
                brush_b = 255;
            }
            else if(is_mouse_left_pressed()&&(point.y>25) && (point.y<35) && (point.x>25) && (point.x<35)){ // yellow square
                brush_r = 255;
                brush_g = 255;
                brush_b = 0;
            }
             else if(is_mouse_left_pressed()&&(point.y>40) && (point.y<50) && (point.x>25) && (point.x<35)){ // orange square
                brush_r = 255;
                brush_g = 165;
                brush_b = 0;
            }
             else if(is_mouse_left_pressed()&&(point.y>55) && (point.y<65) && (point.x>25) && (point.x<35)){ // purple square
                brush_r = 128;
                brush_g = 0;
                brush_b = 128;
            }
             else if(is_mouse_left_pressed()&&(point.y>10) && (point.y<20) && (point.x>40) && (point.x<50)){ // pink square
                brush_r = 255;
                brush_g = 192;
                brush_b = 203;
            }
             else if(is_mouse_left_pressed()&&(point.y>25) && (point.y<35) && (point.x>40) && (point.x<50)){ // brown square
                brush_r = 137;
                brush_g = 81;
                brush_b = 41;
            }
            else if(is_mouse_left_pressed()&&(point.y>40) && (point.y<50) && (point.x>40) && (point.x<50)){ // gray square
                brush_r = 128;
                brush_g = 128;
                brush_b = 128;
            }
            else if(is_mouse_left_pressed()&&(point.y>55) && (point.y<65) && (point.x>40) && (point.x<50)){ // cyan square
                brush_r = 0;
                brush_g = 255;
                brush_b = 255;
            }
            else if(is_mouse_left_pressed()&&(point.y>7) && (point.y<26) && (point.x>70) && (point.x<145)){ // gray tint
               set_pixel_gray(img);
            }
            else if(is_mouse_left_pressed()&&(point.y>30) && (point.y<47) && (point.x>70) && (point.x<145)){ // red tint
                set_pixel_red(img);
            }
            else if(is_mouse_left_pressed()&&(point.y>50) && (point.y<69) && (point.x>70) && (point.x<145)){ // gray tint
                tint(img, brush_r, brush_g, brush_b, tint_strength);
            }
            else if (is_mouse_left_pressed() && (point.y >= 29) && (point.y < 49) && (point.x >= 181) && (point.x < 201)){
                brush_size = 1;
            }
            else if (is_mouse_left_pressed() && (point.y >= 29) && (point.y < 49) && (point.x >= 206) && (point.x < 226)){
                brush_size = 2;
            }
            else if (is_mouse_left_pressed() && (point.y >= 29) && (point.y < 49) && (point.x >= 231) && (point.x < 251)){
                brush_size = 3;
            }
            else if (is_mouse_left_pressed() && (point.y >= 29) && (point.y < 49) && (point.x >= 256) && (point.x < 276)){
                brush_size = 4;
            }
            else if (is_mouse_left_pressed() && (point.y >= 29) && (point.y < 49) && (point.x >= 281) && (point.x < 302)){
                brush_size = 5;
            }
            else if (is_mouse_left_pressed() && (point.y >= 53) && (point.y < 73) && (point.x >= 181) && (point.x < 201)){
                brush_size = 6;
            }
            else if (is_mouse_left_pressed() && (point.y >= 53) && (point.y < 73) && (point.x >= 206) && (point.x < 226)){
                brush_size = 7;
            }
            else if (is_mouse_left_pressed() && (point.y >= 53) && (point.y < 73) && (point.x >= 231) && (point.x < 251)){
                brush_size = 8;
            }
            else if (is_mouse_left_pressed() && (point.y >= 53) && (point.y < 73) && (point.x >= 256) && (point.x < 276)){
                brush_size = 9;
            }
            else if (is_mouse_left_pressed() && (point.y >= 53) && (point.y < 73) && (point.x >= 281) && (point.x < 302)){
                brush_size = 10;
            }
            else if (is_mouse_left_pressed() && (point.y >= 9) && (point.y < 41) && (point.x >= 920) && (point.x < 980)){
                eraser=true;
                tool = 0;
                drawing_shape = false;
            }
            else if (is_mouse_left_pressed() && (point.y >= 45) && (point.y < 72) && (point.x >= 920) && (point.x < 980)){
                eraser=false;
                tool = 0;
                drawing_shape = false;
            }
            else if((is_key_pressed('L')) || (is_mouse_left_pressed() && (point.y>=42) && (point.y < 68) && (point.x >=318) && (point.x <395)) ){
                tool=1;
                eraser = false;
                drawing_shape = false;
            }
            else if (is_key_pressed('E')) //eraser
            {
                eraser = true;
                tool = 0;
                drawing_shape = false;
            }
            else if (is_key_pressed('B')) //brush
            {
                eraser = false;
                tool = 0;
                drawing_shape = false;
            }
            else if (is_key_pressed('R') || (is_mouse_left_pressed() && (point.y>=12) && (point.y < 37) && (point.x >=318) && (point.x <395))) //rectangle
            {
                eraser = false;
                tool = 2;
                drawing_shape = false;
            }
             else if (is_key_pressed('T') || (is_mouse_left_pressed() && (point.y>=42) && (point.y < 68) && (point.x >=398) && (point.x <474)) ) //line
            {
                eraser = false;
                tool = 3;
                drawing_shape = false;
            }
            else if (is_key_pressed('C') || (is_mouse_left_pressed() && (point.y>=12) && (point.y < 37) && (point.x >=398) && (point.x <474))) //triangle
            {
                eraser = false;
                tool = 4;
                drawing_shape = false;
            }
            else if (is_key_pressed('S') || (is_mouse_left_pressed() && (point.y>=11) && (point.y < 69) && (point.x >=480) && (point.x <510))) // circle
            {
                eraser = false;
                tool = 5;
                drawing_shape = false;
            }
            else if (is_mouse_left_pressed() &&
            (tool >= 1 && tool <= 6) &&
            (point.y >= 80 && point.y < img.H + 80) &&
            (point.x >= 0 && point.x < img.W))
            {
                drawing_shape = true;
                x1 = point.x;
                y1 = point.y - 80;
            }
            else if(is_mouse_left_pressed()&& (point.y >= 11) && (point.y < 38) && (point.x >= 525) && (point.x < 589)){ //scaling
                int scale_amount;
                scale_amount=read_number();
                scale(img, scale_amount);
                scale(copy_img, scale_amount);
            }
            else if(is_mouse_left_pressed()&& (point.y >= 43) && (point.y < 68) && (point.x >= 525) && (point.x < 589)){ //stretch
                int stretch_amount;
                int mode;
                cout << "1 for horizontal and 2 for vertical: ";
                mode = read_number();
                stretch_amount= read_number();
                stretch(img, stretch_amount, mode);
                stretch(copy_img, stretch_amount,mode);
            }
            else if(is_mouse_left_pressed()&& (point.y >= 11) && (point.y < 38) && (point.x >= 595) && (point.x < 661)){
                eraser = false;
                tool = 6;
                drawing_shape = false;
            }
            else if(is_key_pressed('M') || is_mouse_left_pressed()&& (point.y >= 43) && (point.y < 68) && (point.x >= 595) && (point.x < 661)){
                int mode;
                cout << "1 for horizontal and 2 for vertical: ";
                mode = read_number();
                mirror(img,mode);
                mirror(copy_img, mode);
            }
            else if(is_mouse_left_pressed() && (point.y >= 12) && (point.y < 37) && (point.x >= 672) && (point.x < 737))
            {
                tool = 0;
                eraser = false;
                drawing_shape = false;

                cout << "Enter the desired Text: ";
                cin >> ws;
                cin.getline(text_label, 500);

                if(!cin)
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid text input!" << endl;
                    continue;
                }

                cout << "Enter font size: ";
                if(!(cin >> font_size))
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid font size!" << endl;
                    continue;
                }
                cin.ignore(1000, '\n');

                if(font_size > 0)
                {
                    tool = 7;
                    cout << "Click on the image to place the text." << endl;
                }
                else
                {
                    cout << "Invalid font size!" << endl;
                }
            }
            // Place text on the image, not on the toolbar.
            else if(is_mouse_left_pressed() && (tool == 7) && (point.x >= 0) && (point.x < img.W) && (point.y >= 80) && (point.y < img.H + 80))
            {
                int width = MeasureText(text_label, font_size) + 10;
                int height = font_size + 10;

                Color text_color = {
                    (unsigned char)brush_r,
                    (unsigned char)brush_g,
                    (unsigned char)brush_b,
                    255
                };

                draw_label(img, width, height, BLANK, text_label, 2, 5, font_size, text_color, point.x, point.y - 80, r, c);
            }
            else if(is_mouse_left_pressed() && (point.y >= 42) && (point.y <= 68) && (point.x >= 675) && (point.x <=735)){

                int thickness;
                cout << "Emter the thickness: ";
                thickness = read_number();
                add_border(img,thickness,brush_r, brush_g, brush_b);
            }
            else if(is_mouse_left_pressed() && (point.y >= 11) && (point.y <= 37) && (point.x >= 744) && (point.x <=805)){

                int thickness;
                cout << "Emter the thickness: ";
                thickness = read_number();
                add_frame(img,thickness,brush_r, brush_g, brush_b);

            }
            else if(is_mouse_left_pressed() && (point.y >= 11) && (point.y <= 71) && (point.x >= 849) && (point.x <=916)){

                Save(img);
            }









            if (drawing_shape == true && IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            {
                x2 = point.x;
                y2 = point.y - 80;

                if (tool == 1){
                    draw_line(img, x1, y1, x2, y2,brush_r, brush_g, brush_b);
                }
                if (tool==2){
                    draw_rectangle(img,x1,y1,x2,y2,brush_r,brush_g,brush_b);
                }
                if(tool==3){
                    draw_trianlge(img,x1,y1,x2,y2,brush_r,brush_g,brush_b);
                }
                if(tool==4){
                    draw_circle(img,x1,y1,x2,y2,brush_r,brush_g,brush_b);
                }
                if(tool==5){
                    draw_arc(img,x1,y1,x2,y2,brush_r,brush_g,brush_b);
                }
                if(tool==6){
                    crop(img,x1,x2,y1,y2);
                    crop(copy_img, x1, x2, y1, y2);
                }

                drawing_shape = false;
            }

           
            

            // is_mouse_left_pressed: true only in the one frame the button goes down
            if (is_mouse_left_pressed()) {
                Position pos = get_mouse_pos();
                cout << "Clicked at " << pos.x << ", " << pos.y
                    << " after " << get_time() << " seconds\n";
            }

            // is_mouse_left_down: true in EVERY frame while the button is held
            if (is_mouse_left_down() && (tool == 0) && (point.y >= 80) && (point.y < img.H + 80) && (point.x >= 0) && (point.x < img.W)) {
                Position pos = get_mouse_pos();

                // 5x5 patch (25 pixels around cursor), clamped to image bounds
                int dy = -brush_size;
                while (dy <= brush_size) {
                    int dx = -brush_size;
                    while (dx <= brush_size) {
                        int px = pos.x + dx;
                        int py = pos.y + dy-80;
                        if ((px >= 0 && px < img.W) &&(py >= 0 && py < img.H) && (dx * dx + dy * dy <= brush_size * brush_size)) { // x^2 + y^2 <= r^2
                            if (eraser == true)
                                {
                                    set_pixel(img, px, py, copy_img.pic[py][px][0], copy_img.pic[py][px][1], copy_img.pic[py][px][2]);
                                }
                                else
                                {
                                    set_pixel(img, px, py, brush_r, brush_g, brush_b);
                                }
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