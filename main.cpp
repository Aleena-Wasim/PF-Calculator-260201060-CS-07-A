#include "raylib.h"

int main()
{
    InitWindow(400,520,"My Calculator");
    SetTargetFPS(60);

    // Button names using a 2D array
    const char *buttons[4][4]={
        {"7","8","9","/"},
        {"4","5","6","*"},
        {"1","2","3","-"},
        {"C","0","=","+"}
    };

    float current=0;
    float first=0;
    float second=0;
    float result=0;

    char op=0;
    bool secondNumber=false;
    bool finished=false;

    Rectangle btn;

    while(!WindowShouldClose())
    {
        Vector2 mouse=GetMousePosition();

        // Check button clicks
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            for(int i=0;i<4;i++)
            {
                for(int j=0;j<4;j++)
                {
                    btn={(float)(30+j*85),(float)(160+i*75),75,65};

                    if(CheckCollisionPointRec(mouse,btn))
                    {
                        const char *key=buttons[i][j];

                        // Clear button
                        if(key[0]=='C')
                        {
                            current=0;
                            first=0;
                            second=0;
                            result=0;
                            op=0;
                            secondNumber=false;
                            finished=false;
                        }

                        // Number buttons
                        else if(key[0]>='0' && key[0]<='9')
                        {
                            if(finished)
                            {
                                current=0;
                                finished=false;
                            }

                            current=current*10+(key[0]-'0');
                        }

                        // Equal button
                        else if(key[0]=='=')
                        {
                            if(op!=0)
                            {
                                second=current;

                                switch(op)
                                {
                                    case '+':
                                        result=first+second;
                                        break;

                                    case '-':
                                        result=first-second;
                                        break;

                                    case '*':
                                        result=first*second;
                                        break;

                                    case '/':
                                        if(second!=0)
                                            result=first/second;
                                        else
                                            result=0;
                                        break;
                                }

                                current=result;
                                op=0;
                                secondNumber=false;
                                finished=true;
                            }
                        }

                        // Operator buttons
                        else
                        {
                            if(!secondNumber && !finished)
                            {
                                first=current;
                                op=key[0];
                                current=0;
                                secondNumber=true;
                            }
                            else if(finished)
                            {
                                first=current;
                                op=key[0];
                                current=0;
                                secondNumber=true;
                                finished=false;
                            }
                        }
                    }
                }
            }
        }

        BeginDrawing();
        ClearBackground(Color{245,240,255,255});

        DrawText("MY CALCULATOR",105,25,22,DARKPURPLE);

        // Display
        DrawRectangle(30,65,340,75,WHITE);

        if(op!=0)
            DrawText(TextFormat("%g %c %g",first,op,current),45,88,25,DARKPURPLE);
        else
            DrawText(TextFormat("%g",current),45,88,25,DARKPURPLE);

        // Draw buttons
        for(int i=0;i<4;i++)
        {
            for(int j=0;j<4;j++)
            {
                btn={(float)(30+j*85),(float)(160+i*75),75,65};

                Color buttonColor=Color{220,205,245,255};

                if(buttons[i][j][0]=='=')
                    buttonColor=Color{170,130,220,255};

                if(buttons[i][j][0]=='C')
                    buttonColor=Color{245,190,210,255};

                if(j==3)
                    buttonColor=Color{195,170,230,255};

                DrawRectangleRec(btn,buttonColor);
                DrawText(buttons[i][j],btn.x+25,btn.y+18,28,DARKPURPLE);
            }
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
