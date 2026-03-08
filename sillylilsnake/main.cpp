#include <iostream>
#include <vector>
#include <cmath>
#include <thread>
#include <chrono>
#include <windows.h>
#include <deque>
#include <bits/stdc++.h>
#include <random>
#include <string>
#include <fstream>

using namespace std;
#define height 12
#define width 100
bool game_over = false;

void gotoxy(int x, int y)
{
    COORD pos = {x,y};
    HANDLE fhandle = GetStdHandle(STD_OUTPUT_HANDLE);//need a handle for accessing output device
    SetConsoleCursorPosition(fhandle,pos);
}
void gotoxy(COORD pos)
{
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),pos);
}
void writeAt(int x, int y , char c)
{
    HANDLE fhandle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD written; //number of chars written
    COORD pos = {(short)x,(short)y};
    WriteConsoleOutputCharacter(fhandle,&c, 1,pos , &written);
}
COORD get_cursor_pos()
{
    HANDLE fhandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi; //file like variables that saves the data as bits
    if(GetConsoleScreenBufferInfo(fhandle,&csbi)) //saves the data of the current settings into csbi
        return csbi.dwCursorPosition;
    else return {0,0};
}
void cont_console()
{
    HANDLE fhandle = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode; //double word aka 32 bit unsigned int that represents data
    GetConsoleMode(fhandle,&mode);
    mode &= ~ENABLE_LINE_INPUT; // to remove the need to press enter after every input
    SetConsoleMode(fhandle, mode &= ~ENABLE_ECHO_INPUT); //to remove echoing of input on screen
}
    int grid [height][width] = {0};
class game
{
private:
    int h = height, w = width;
    COORD food_pos;
public:
    void draw_grid()
     {
        for(int i = 0 ; i< h ; ++i)
        {
            for(int j = 0 ; j<w; ++j)
                {
                writeAt(j,i,'.');}
        }

     }

     COORD get_food_pos()
     {
         return food_pos;
     }
     bool are_points_avail(int x,int y)
     {
        return (grid[y][x]==1)? false: true;
     }
     void food_timer()
     {

         while(1){
         if(game_over==true) {return;}
         int n = 5;
         COORD temp = food_pos;
         while(n--)
         {
             if(game_over==true) {return;}
             this_thread::sleep_for(chrono::seconds(1));
             if(temp.X!=food_pos.X&&temp.Y!=food_pos.Y)break;

         }
         if(game_over==true) {return;}
         writeAt(food_pos.X,food_pos.Y,'.');
         this_thread::sleep_for(chrono::milliseconds(450));
         writeAt(food_pos.X,food_pos.Y,'8');
         if(temp.X!=food_pos.X&&temp.Y!=food_pos.Y)continue;
         this_thread::sleep_for(chrono::milliseconds(400));
         writeAt(food_pos.X,food_pos.Y,'.');
         this_thread::sleep_for(chrono::milliseconds(350));
         writeAt(food_pos.X,food_pos.Y,'8');
         if(temp.X!=food_pos.X&&temp.Y!=food_pos.Y)continue;
         this_thread::sleep_for(chrono::milliseconds(300));
         writeAt(food_pos.X,food_pos.Y,'.');
         grid[food_pos.Y][food_pos.X]=0;
         put_food();

      }

    }


    void put_food ()
    {
        int xmin = 0, xmax = width-1, ymin =0 , ymax= height-1;
        int randomx,randomy;
        static random_device rd;
        static mt19937 gen(rd());
        while(1){
        uniform_int_distribution<> distribx (xmin,xmax);
        uniform_int_distribution<>distriby(ymin,ymax);
        randomx = distribx(gen);
        randomy = distriby(gen);
        if(are_points_avail(randomx,randomy)) break;
        }
        food_pos ={randomx,randomy};
        writeAt(randomx,randomy,'8');
        grid[randomy][randomx]=2;



    }
    void left2rightob()
    {
        while(1){
        this_thread::sleep_for(chrono::milliseconds(1500));
        for (int j = width-1; j>=0 ; --j)
        {   if(game_over==true) {return;}
            for(int i = 2 ; i<height-2; ++i)
            {
                if (grid[i][j]==1) {game_over=true; return;}
                if(j!=width-1)
                {
                   if(grid[i][j+1]!=2)
                   {
                     writeAt(j+1,i,'.');
                     grid[i][j+1]=0;
                   }
                }
                else
                {
                    if(grid[i][0]!=2)
                   {
                     writeAt(0,i,'.');
                     grid[i][0]=0;
                   }
                }
                if(grid[i][j]!=2)
                 {
                   writeAt(j,i,'|');
                   grid[i][j]=-1;
                 }
            }
            this_thread::sleep_for(chrono::milliseconds(70));
        }
    } }


    void right2leftob()
    {
        while(1){
        this_thread::sleep_for(chrono::milliseconds(7000));
        for (int j = 0; j<=width-1 ; ++j)
        {  if(game_over==true) {return;}
            for(int i = 3 ; i<height-3; ++i)
            {
                if (grid[i][j]==1) {game_over=true; return;}
                if(j!=0)
                {
                   if(grid[i][j-1]!=2)
                   {
                     writeAt(j-1,i,'.');
                     grid[i][j-1]=0;
                   }
                }
                else
                {
                    if(grid[i][0]!=2)
                   {
                     writeAt(0,i,'.');
                     grid[i][0]=0;
                   }
                }
                if(grid[i][j]!=2)
                 {
                   writeAt(j,i,'|');
                   grid[i][j]=-1;
                 }
            }
            this_thread::sleep_for(chrono::milliseconds(50));
        }
    } }


};




class snake
{
private:
    deque<COORD>snake_size;
    int score;
public:
    snake()
        {
        //snake_size.push_back({1,0});
        snake_size.push_back({0,0});
        score=0;
        }// 0 1 2
    void set_cursor_head()
    {
        gotoxy(snake_size.front());
    }
    void get_score()
    {
        static int multiplier = 10;
        static int condition = 5;
        static int prev_cond = 5;
        if(condition!= 0)
        {
            condition--;
            score += multiplier;

        }
        else
        {
            multiplier += 10;
            condition = prev_cond * 2;
        }

    }
    void add_score ()
    {
        fstream myfile;
        myfile.open("scores.txt",ios ::app );
        myfile<<score<<endl;
        myfile.close();

    }
    int get_highscore()
    {
        fstream myfile;
        myfile.open("scores.txt", ios::in);
        int temp, hs =0;
        while(myfile>>temp)
        {
            if(temp>hs)
                hs=temp;

        }
        myfile.close();
        return hs;
    }
    bool check_food (int x,int y)
    {
        return (grid[y][x]==2)? get_score(),grid[y][x]=0,true:false;
    }
    bool collide (int x ,int y)
    {
        if (grid[y][x]==-1) return true;
        if(snake_size.size()>1) {
        COORD body = snake_size[1];
        if (grid[y][x]==1&&y!=body.Y&&x!=body.X ){game_over==true;return true;}
        else return false;
        return false;}
        return false;
    }
    void lose ()
    {
        while(1){
        if(game_over==true){
        char buffer;
        const std:: string gameover =R"(
    #######      ###    ##     ## ########     ######  ##     ## ######## ########
   ##     ##    ## ##   ###   ### ##          ##    ## ##     ## ##       ##     ##
   ##          ##   ##  #### #### ##          ##    ## ##     ## ##       ##     ##
   ##    #### ##     ## ## ### ## ######      ##    ## ##     ## #######   ########
   ##     ##  ######### ##     ## ##          ##    ##  ##   ##  ##       ##   ##
   ##     ##  ##     ## ##     ## ##          ##    ##   ## ##   ##       ##    ##
    ######    ##     ## ##     ## ########     ######     ###    ######## ##     ##


               ###                #####         ########      ########    #########
               ###              ##     ##       ##            ##          ##      ##
               ###              ##     ##       ##            ##          ##      ##
               ###              ##     ##       ##            ##          ##      ##
               ###              ##     ##       #########     #########   ##########
               ###              ##     ##               ##    ##          ##   ##
               ###              ##     ##               ##    ##          ##    ##
               ###########      ##     ##               ##    ##          ##     ##
                ##########        #####         ########       ########   ##       ##
)";
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
        int w = csbi.srWindow.Right - csbi.srWindow.Left +1;
        int h = csbi.srWindow.Bottom - csbi.srWindow.Top +1;
        int textw = 80;
        int texth = 7;
        int startx = (w-textw)/2;
        int starty = (h=texth)/2;
        system("cls");
        gotoxy(startx,starty);
        cout<<gameover;
        add_score();
        gotoxy(startx+17,starty+20);
        cout<<"Your Score is "<<score;
        gotoxy(startx+17,starty+22);
        cout<<"Highest score is "<<get_highscore();
        gotoxy(startx+22,starty+26);
        cont_console();
        cin>>buffer;
        }}


    }
   void smove (int dx, int dy)
   {
         if(game_over!=true){
         COORD headpos = snake_size.front();
         headpos.X+=dx;
         headpos.Y+=dy;
         if(headpos.X==width) headpos.X=0;
         if(headpos.X==-1) headpos.X=width-1;

         if(headpos.Y==height) headpos.Y=0;
         if(headpos.Y==-1) headpos.Y=height-1;
         if(collide(headpos.X,headpos.Y)) {game_over=true;lose();return;}
         writeAt(headpos.X,headpos.Y,'#');
         snake_size.push_front(headpos);
         if(!check_food(headpos.X,headpos.Y)){
         writeAt(snake_size.back().X,snake_size.back().Y,'.');
         grid[snake_size.back().Y][snake_size.back().X]=0;
         snake_size.pop_back();
         grid[headpos.Y][headpos.X]=1;}
         }
   }
   void lose_back()
   {

       grid[snake_size.back().Y][snake_size.back().X] =0;
       snake_size.pop_back();
   }
   void starve()
   {
      while(1)
      {
        if(game_over==true) {return;}
        int temp = snake_size.size();
        int n = 7;
        while(n--)
        {
           if(game_over==true) {return;}
           this_thread::sleep_for(chrono::seconds(1));
           if(temp!=snake_size.size())break;
        }
          if(n<0)
          {
            if(game_over==true) {return;}
            writeAt(snake_size.back().X,snake_size.back().Y,'.');
            this_thread::sleep_for(chrono::milliseconds(450));
            writeAt(snake_size.back().X,snake_size.back().Y,'#');
            if(temp!=snake_size.size())continue;
            this_thread::sleep_for(chrono::milliseconds(400));
            writeAt(snake_size.back().X,snake_size.back().Y,'.');
            grid[snake_size.back().Y][snake_size.back().X]=0;
            snake_size.pop_back();
          }
          if(snake_size.size()==0) {game_over=true;} //lose();}
      }
   }




    void control(char button)
    {
        if(button=='d'||button == 'D')
        {
            smove(1,0);
        }
        if(button=='a'||button == 'A')
        {
            smove(-1,0);
        }
        if(button=='s'||button == 'S')
        {
            smove(0,1);
        }
        if(button=='w'||button == 'W')
        {
            smove(0,-1);
        }

    }


};



int main()
{
thread t1,t2,t3,t4,t5;
cont_console();
game g1;
snake s1;
COORD holder;
g1.draw_grid();
gotoxy(0,0);
g1.put_food();
t1=thread(&game::food_timer,&g1);
t1.detach();
t2=thread(&snake::starve,&s1);
t2.detach();
t3 = thread(&game::left2rightob,&g1);
t3.detach();
t4=thread(&snake::lose,&s1);
t4.detach();
t5=thread(&game::right2leftob, &g1);
t5.detach();

while (1)
{
if(game_over==true)
{
    // t1.join();t2.join();t3.join();
    s1.lose();
    break;
}
char c;
if(game_over!=true)
{cin>>c;
s1.control(c);}
holder = g1.get_food_pos();
if(grid[holder.Y][holder.X]==0)
   g1.put_food();

}
gotoxy(0,81);
return 0 ;
}










