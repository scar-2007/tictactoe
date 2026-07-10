#include <SFML/Graphics.hpp>

int main()
{
    //states
    char state[3][3] = {
        {' ',' ',' '},
        {' ',' ',' '},
        {' ',' ',' '}

    };

    //position of cursor
    int cursor_x = 1;
    int cursor_y = 1;

    //turn
    bool is_x_turn = true;

    //winner
    char winner = ' ';

	sf::RenderWindow window(sf::VideoMode({ 600, 600 }), "tic-tac-toe");

    //shapes
    sf::CircleShape circle;
    sf::RectangleShape line;
    sf::RectangleShape cursor;
    circle.setPointCount(60);

    //lambda function for X
    auto DrawX = [&](float position_x, float position_y)
        {
            sf::Vector2f positionx(position_x / 2.f, position_y / 2.f); //defining position
            line.setSize({ 200.f,20.f });
            line.setOrigin(line.getGeometricCenter());
            line.setFillColor(sf::Color(170, 255, 0));
            line.setPosition(positionx);
            line.setRotation(sf::degrees(45.f));
            window.draw(line);
            line.setRotation(sf::degrees(-45.f));
            window.draw(line);
        };

    //lambda function for O
    auto DrawO = [&](float position_x, float position_y)
        {
            sf::Vector2f position_o(position_x / 2.f, position_y / 2.f); //defining position 
            circle.setRadius(100.f);
            circle.setOrigin(circle.getGeometricCenter());
            circle.setFillColor(sf::Color::Transparent);
            circle.setOutlineColor(sf::Color::Blue);
            circle.setOutlineThickness(-20.f); //thickness inward         
            circle.setPosition(position_o);//at center
            window.draw(circle);

        };

    //lambda function for winning lines
    auto DrawWinningL = [&](float position_x, float position_y, float angle, float scale=1.f)
        {
            sf::Vector2f position_l(position_x / 2.f, position_y / 2.f); //defining position
            line.setSize({ 600.f*scale,10.f });
            line.setOrigin(line.getGeometricCenter());
            line.setFillColor(sf::Color::White);            
            line.setPosition(position_l);
            line.setRotation(sf::degrees(angle));
            window.draw(line);
        };
	
    //lambda function for cursor
    auto Drawcursor = [&](float position_x, float position_y)
        {
            sf::Vector2f positionc(position_x / 2.f, position_y / 2.f); //defining position
            cursor.setSize({ 200.f,200.f });
            cursor.setOrigin(cursor.getGeometricCenter());
            cursor.setFillColor(sf::Color::Transparent);
            cursor.setOutlineThickness(-10.f);
            cursor.setPosition(positionc);
            window.draw(cursor);
        };

	while (window.isOpen()) 
	{
        while (const std::optional event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>()) {
                window.close();
            }


                      
            //keybord control
            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                //no winner yet
                if (winner == ' ')
                {
                    if ((key->scancode == sf::Keyboard::Scancode::A) && (cursor_x > 0))
                        cursor_x--;
                    if ((key->scancode == sf::Keyboard::Scancode::D) && (cursor_x < 2))
                        cursor_x++;
                    if ((key->scancode == sf::Keyboard::Scancode::W) && (cursor_y > 0))
                        cursor_y--;
                    if ((key->scancode == sf::Keyboard::Scancode::S) && (cursor_y < 2))
                        cursor_y++;

                    //marking X and O if empty
                    if ((key->scancode == sf::Keyboard::Scancode::Space) && (state[cursor_y][cursor_x] = ' '))
                    {
                        if (is_x_turn)
                            state[cursor_y][cursor_x] = 'X';
                        else
                            state[cursor_y][cursor_x] = 'O';
                        //switch turn
                        is_x_turn = !is_x_turn;

                    }
                }

                //restart with esc
                if (key->scancode == sf::Keyboard::Scancode::Escape)
                {
                    for (int i = 0; i < 3; i++)
                        for (int j = 0; j < 3; j++)
                            state[i][j] = ' ';

                    cursor_x = 1;
                    cursor_y = 1;
                    
                    is_x_turn = true;

                    winner = ' ';

                }

                   
            }

        }


        //window size
        float window_w = window.getView().getSize().x;
        float window_h = window.getView().getSize().y;
        float window_min = (window_w < window_h) ? window_w : window_h;

        window.clear(sf::Color(64, 64, 64));
         
                
        //loop to draw      
        for (int j = 0; j < 3; j++) {

            for (int i = 0; i < 3; i++) {
                //draw O
                if (state[j][i] == 'O') 
                    DrawO(window_w + 400.f * (i - 1), window_h + 400.f * (j - 1));
                                                
                //draw x
                if (state[j][i] == 'X') 
                    DrawX(window_w + 400.f * (i - 1), window_h + 400.f * (j - 1));
                
            }

        }


        //game logic
                
        //drawing winning line
        for (int i = 0; i < 3; i++) {
            
            //horizontal win
            if ((state[i][0] != ' ') && (state[i][0] == state[i][1]) && (state[i][1] == state[i][2]))
            {
                DrawWinningL(window_w, window_h + 400.f * (i - 1), 0.f);
                winner = state[i][0];
            }
            //vertical win
            if ((state[0][i] != ' ') && (state[0][i] == state[1][i]) && (state[1][i] == state[2][i]))
            {
                DrawWinningL(window_w + 400.f*(i - 1), window_h, 90.f);
                winner = state[i][0];
            }
       
        }
        //diagonal win
        if ((state[0][0] != ' ') && (state[0][0] == state[1][1]) && (state[1][1] == state[2][2]))
        {
            DrawWinningL(window_w, window_h, 45.f, 1.4f);//scalling to match width of window
            winner = state[0][0];
        }
        if ((state[0][2] != ' ') && (state[0][2] == state[1][1]) && (state[1][1] == state[2][0]))
        {
            DrawWinningL(window_w, window_h, -45.f, 1.4f);//scalling to match width of window
            winner = state[0][2];
        }
            
        

        //cursor
        if (winner ==' ')
            Drawcursor(window_w + 400.f*(cursor_x-1), window_h+400.f * (cursor_y - 1));



        window.display();

        

	}






}