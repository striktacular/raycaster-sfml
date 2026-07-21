

#include <iostream>
#include <SFML/Graphics.hpp>
#include <cmath>
#define PI 3.1415926
#define P2 PI/2
#define P3 3*PI/2
#define DR 0.0174533


float plX,plY;

int mapW  =  8;
int mapH  =  8;
int mapSize  =  64;
const float EPS = 0.0001f;

sf::Color box;


float pdx, pdy, playerAngle;


int level[]={
1,1,1,1,1,1,1,1,
1,0,1,0,0,0,0,1,
1,0,1,0,0,0,0,1,
1,0,1,0,0,1,0,1,
1,0,1,0,0,0,0,1,
1,0,0,0,0,0,0,1,
1,0,0,0,1,0,0,1,
1,1,1,1,1,1,1,1,
};



void gameInit()
{
    plX =300;
    plY =300;
    playerAngle = 0;
    pdx = std::cos(playerAngle)*5; pdy = std::sin(playerAngle)*5;

}


float distFunc(float a1,float a2,float b1,float b2, float angle){

    return std::sqrt((a1-b1)*(a1-b1) + (a2-b2)*(a2-b2));

}


void drawRaycaster(sf::RenderWindow& window){
    int r,mx,my,mp,dof;
    float rx,ry,ra,xo,yo,disT;
    sf::Color colorbg;
    ra = playerAngle-DR*30; if(ra<0){ra+=2*PI; } if(ra>2*PI){ra-=2*PI; } 


    for(r = 0 ; r<60 ; r++){
        

        dof = 0;

        float disH = 1000000;
        float hx=plX, hy = plY;



        float atan = -1/std::tan(ra);
        if(ra>PI){ry = (((int)plY>>6)<<6)-0.0001; rx = (plY-ry)*atan  +  plX; yo=-64; xo =-yo*atan;}
        if(ra<PI){ry = (((int)plY>>6)<<6)+64; rx = (plY-ry)*atan  +  plX; yo=64; xo =-yo*atan;}


        

        if(std::abs(ra) < EPS ||
        std::abs(ra-PI) < EPS)
        {
            rx=plX;
            ry=plY;
            dof=8;
        }


        while (dof<8){
            mx = (int) (rx) >>6 ; my=(int)(ry)>>6;mp = my*mapW+mx;
            if(mp>0 && mp<mapW*mapH && level[mp]==1){hx=rx; hy=ry; disH=distFunc(plX,plY,hx,hy,ra);dof=8;}
            else{
                rx+=xo; ry+=yo; dof+=1;
            }
        }


           


        sf::RectangleShape line3d;





        dof = 0;

        float disV = 1000000;
        float vx=plX, vy = plY;


        float ntan = -std::tan(ra);
        if(ra>P2 && ra<P3){rx = (((int)plX>>6)<<6)-0.0001; ry = (plX-rx)*ntan  +  plY; xo=-64; yo =-xo*ntan;}
        if(ra<P2 || ra>P3){rx = (((int)plX>>6)<<6)+64; ry = (plX-rx)*ntan  +  plY; xo=64; yo =-xo*ntan;}


        if(std::abs(ra-P2) < EPS ||
        std::abs(ra-P3) < EPS)
        {
            rx=plX;
            ry=plY;
            dof=8;
        }


        while (dof<8){
            mx = (int) (rx) >>6 ; my=(int)(ry)>>6;mp = my*mapW+mx;
            if(mp>0 && mp<mapW*mapH && level[mp]==1){vx=rx; vy=ry; disV=distFunc(plX,plY,vx,vy,ra);dof=8;}
            else{
                rx+=xo; ry+=yo; dof+=1;
            }

        }


        if(disH<disV){rx=hx;ry=hy; disT=disH;  colorbg = sf::Color(0,200,0);}
        if(disH>=disV){rx=vx;ry=vy; disT=disV; colorbg = sf::Color(0,150,0);}

            std::array line =
        {
            sf::Vertex{sf::Vector2f(plX, plY),sf::Color::Green},
            sf::Vertex{sf::Vector2f(rx, ry),sf::Color::Green}
        };


        window.draw(line.data(),line.size(),sf::PrimitiveType::Lines);


        float ca = playerAngle-ra; 
        if(ca>2*PI) ca-=2*PI;
        if(ca<0) ca+=2*PI;

        disT = std::cos(ca)*disT;

        float lineHeight = (mapSize*320)/disT;

       



        if(lineHeight>320) lineHeight = 320;

        line3d.setSize({8,lineHeight});
        line3d.setFillColor(colorbg);

        auto bounds = line3d.getLocalBounds();
        line3d.setOrigin({
            bounds.size.x / 2.f,
            bounds.size.y / 2.f
        });


        line3d.setPosition({r*8+530,160});

        window.draw(line3d);

        ra+=DR;
        if(ra < 0)      ra += 2*PI;
        if(ra > 2*PI)   ra -= 2*PI;
    }



}




void drawBox(sf::RectangleShape& rect, sf::RenderWindow& window){
    rect.setRotation(sf::degrees(0));

    float x,y, xOff, yOff;
    for(y=0;y<mapH;y++){

        for(x=0;x<mapW;x++){
            int index = y*mapW + x;

            if(level[index] == 1){
                rect.setFillColor(sf::Color::Red);
            }
            if(level[index] == 0){
                rect.setFillColor(sf::Color::Black);
            }
            xOff = x*mapSize;
            yOff = y*mapSize;

            rect.setSize({mapSize-2,mapSize-2});
            rect.setPosition({xOff,yOff});

            window.draw(rect);

        }

    }


   

}





void takeInput(){


    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        {
               
            playerAngle+=0.05;
            if(playerAngle>2*PI) playerAngle-=2*PI;
            pdx = std::cos(playerAngle)*5; pdy = std::sin(playerAngle)*5;
        }

         
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        {
            playerAngle-=0.05;
            if(playerAngle<0) playerAngle+=2*PI;
            pdx = std::cos(playerAngle)*5; pdy = std::sin(playerAngle)*5;
        }


        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        {
               
            plX += pdx; plY += pdy;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        {
                
            plX -= pdx; plY -= pdy;
        }

}



void drawVision(sf::RenderWindow& window, sf::RectangleShape& rect){

    rect.setFillColor(sf::Color::Yellow);
    rect.setPosition({plX+5,plY+5});
    rect.setRotation(sf::radians(playerAngle));
    rect.setSize({20,1});
    window.draw(rect);


}





int main()
{
    sf::RenderWindow window(sf::VideoMode({1024, 512}), "RayCaster Engine");
    

    sf::RectangleShape player({10,10});
    player.setFillColor(sf::Color::Yellow);

    sf::RectangleShape box({0,0});
   

    window.setFramerateLimit(60);;

    sf::Clock clock;
    sf::Color bg(40,40,40);


    gameInit();


    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        takeInput();



        



        float dt = clock.restart().asSeconds();
        //std::cout<<dt<<'\n';

        window.clear(bg);

        drawBox(box,window);

        drawRaycaster(window);
        drawVision(window,box);
        window.draw(player);
        player.setPosition({plX,plY});





        window.display();
    }
}




