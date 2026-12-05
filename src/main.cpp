#include <SFML/Graphics.hpp>
#include <bits/stdc++.h>
#define pii pair<int,int>
using namespace std;
using namespace sf;

set<pii> Sel;

int hitungTetangga(int x, int y){
    int total = 0;
    for(int dx = -1; dx <= 1; dx++){
        for(int dy = -1; dy <= 1; dy++){
            if(dx == 0 and dy == 0) continue;
            if(Sel.count({x + dx, y + dy})) total++;
        }
    }
    return total;
}

set<pii> Generasi(){
    set<pii> genBaru;

    for(const auto& sel : Sel){
        int jumlahTetangga = hitungTetangga(sel.first, sel.second);

        if(jumlahTetangga == 3 or jumlahTetangga == 2){
            genBaru.insert(sel);
        }

        for(int dx = -1; dx <= 1; dx++){
            for(int dy = -1; dy <= 1; dy++){
                int tetanggaX = sel.first + dx;
                int tetanggaY = sel.second + dy;

                if(Sel.count({tetanggaX, tetanggaY}) == 0){
                    if(hitungTetangga(tetanggaX, tetanggaY) == 3){
                        genBaru.insert({tetanggaX, tetanggaY});
                    }
                }
            }
        }
    }
    return genBaru;
}

void Draw(RenderWindow &window, set<pii> &Sel, int ukuranSel){
    RectangleShape bentukSel(Vector2f(ukuranSel - 1, ukuranSel - 1));
    bentukSel.setFillColor(Color::White);

    for(const auto& sel: Sel){
        bentukSel.setPosition(sel.first * ukuranSel, sel.second * ukuranSel);
        window.draw(bentukSel);
    }
}

signed main(){
    RenderWindow window;
    window.create(VideoMode(600, 480), "Conway's Game of Life");

    Image icon;
    icon.loadFromFile("icon.png");
    
    window.setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr());

    bool isSimulasiRunning = false;
    int besaranSel = 10;

    window.setFramerateLimit(15);
    while(window.isOpen()){
        Event event;
        while(window.pollEvent(event)){
            if(event.type == Event::Closed){
                window.close();
            }
            if(event.type == Event::KeyPressed && event.key.code == Keyboard::Space){
                isSimulasiRunning = !isSimulasiRunning;
            }
        }

        if(Mouse::isButtonPressed(Mouse::Left)){
            Vector2i mousePos = Mouse::getPosition(window);

            int gridX = mousePos.x / besaranSel;
            int gridY = mousePos.y / besaranSel;

            if((0 <= mousePos.x && mousePos.x <= 600) && (0 <= mousePos.y && mousePos.y <= 480)){
                Sel.insert({gridX, gridY});
            }
        }

        if(Mouse::isButtonPressed(Mouse::Right)){
            Vector2i mousePos = Mouse::getPosition(window);

            int gridX = mousePos.x / besaranSel;
            int gridY = mousePos.y / besaranSel;

            if((0 <= mousePos.x && mousePos.x <= 600) && (0 <= mousePos.y && mousePos.y <= 480)){
                Sel.erase({gridX, gridY});
            }
        }

        window.clear(Color::Black);

        if(isSimulasiRunning){
            Sel = Generasi();
        }

        Draw(window, Sel, besaranSel);

        window.display();
    }

    return 0;
}