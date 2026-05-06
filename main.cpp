#include <iostream>
#include <fstream>
#include <random>
#include <SFML/Graphics.hpp>



#include "field.h"
#include "cell.h"
#include "math.h"
#include "gconsts.h"



class View
{
private:

    static const sf::Vector2f size() {return {130.f * 1.6f, 70.f * 1.6f};};
    static const sf::Vector2f position() {return {size().x / 2.f, size().y / 2.f};};

    sf::View m_view;
    int m_hor_dir;
    int m_vert_dir;
    int m_zoom_dir;
    
    void set_default()
    {
        m_view.setCenter(position());
        m_view.setSize(size());
    }

public:

    View() :
        m_view(position(), size()),
        m_hor_dir(0),
        m_vert_dir(0),
        m_zoom_dir(0)
    {

    };

    void on_event(const sf::Event &event)
    {
        switch (event.type)
        {
        case sf::Event::EventType::KeyPressed:
            switch (event.key.code)
            {
            case sf::Keyboard::A:
                m_hor_dir = -1;
                break;
            case sf::Keyboard::D:
                m_hor_dir = 1;
                break;
            case sf::Keyboard::W:
                m_vert_dir = -1;
                break;
            case sf::Keyboard::S:
                m_vert_dir = 1;
                break;
            case sf::Keyboard::Q:
                m_zoom_dir = 1;
                break;
            case sf::Keyboard::E:
                m_zoom_dir = -1;
                break;
            case sf::Keyboard::Escape:
                this->set_default();
                break;
            }
            break;
        case sf::Event::EventType::KeyReleased:
            switch (event.key.code)
            {
            case sf::Keyboard::A:
                if (m_hor_dir == -1)
                    m_hor_dir = 0;
                break;
            case sf::Keyboard::D:
                if (m_hor_dir == 1)
                    m_hor_dir = 0;
                break;
            case sf::Keyboard::W:
                if (m_vert_dir == -1)
                    m_vert_dir = 0;
                break;
            case sf::Keyboard::S:
                if (m_vert_dir == 1)
                    m_vert_dir = 0;
                break;
            case sf::Keyboard::Q:
                if (m_zoom_dir == 1)
                    m_zoom_dir = 0;
                break;
            case sf::Keyboard::E:
                if (m_zoom_dir == -1)
                    m_zoom_dir = 0;
                break;
            }
            break;
        case sf::Event::EventType::MouseWheelScrolled:
            m_view.zoom(1.f + (LSGConsts::view_zoom_vel() * event.mouseWheelScroll.delta * -0.1f));
            break;
        }
    };

    void update(const float dt)
    {
        m_view.move(
            m_view.getSize().x * LSGConsts::view_velocity() * m_hor_dir * dt,
            m_view.getSize().y * LSGConsts::view_velocity() * m_vert_dir * dt
            );
        m_view.zoom(1.f + LSGConsts::view_zoom_vel() * m_zoom_dir * dt);
    };

    const sf::View & get_view() {return m_view;};

};



void load_from_file(std::string file_name, std::stringstream &container)
{
    std::ifstream in(file_name + std::string(".txt"), std::ios::binary);
    std::string buff;
    while (std::getline(in, buff))
    {
        container << buff;
    };
}



int main()
{
    std::stringstream consts_data;
    load_from_file("sim_consts", consts_data);
    LSGConsts::load_from(consts_data);

    int seed;
    if (LSGConsts::is_custom_seed())
        seed = LSGConsts::seed();
    else
        std::cin >> seed;
    std::srand(seed);

    const sf::Vector2i win_size = LSGConsts::window_size();
    sf::RenderWindow window(
        sf::VideoMode(win_size.x, win_size.y),
        LSGConsts::program_tile(), sf::Style::Close
        );
    View view;
    

    Field field(&window);
    /*for (int i = 0; i < 1000; ++i)
        field.calc_simulation_step();
    std::ofstream out("out.txt");
    out << field.print();
    out.close();
    out.open("saved_field.txt");
    out << field.save();
    out.close();

    std::ifstream in("saved_field.txt");
    std::stringstream data;
    std::string buff;
    while (std::getline(in, buff))
    {
        data << buff;
    };
    field.load(data);
    out.open("out_after_saving.txt");
    out << field.print();*/

    /*DNA dna;
    for (int i = 0; i < 1000; ++i)
        dna.mutate();
    std::ofstream out("out.txt");
    out << dna.print();
    out.close();
    out.open("saved_dna.txt");
    out << dna.save();
    out.close();

    std::ifstream in("saved_dna.txt");
    std::stringstream data;
    std::string buff;
    while (std::getline(in, buff))
    {
        data << buff;
    };
    dna.load(data);
    std::ofstream out("out_after_saving.txt");
    out << dna.print();*/



    bool sim_is_allow = false;
    int sim_speed = 1;
    long long sim_step_num = 0;



    sf::Clock clock;
    sf::Time prev_time(clock.getElapsedTime());
    while (window.isOpen())
    {
        const sf::Time cur_time = clock.getElapsedTime();
        const float dt = cur_time.asSeconds() - prev_time.asSeconds();

        sf::Event event;
        while (window.pollEvent(event))
        {
            view.on_event(event);
            field.on_event(event);

            switch (event.type)
            {
            case sf::Event::Closed:
                window.close();
                break;
            case sf::Event::KeyPressed:
                switch (event.key.code)
                {
                case sf::Keyboard::R:
                    sim_is_allow = true;
                    break;
                case sf::Keyboard::Space:
                    sim_is_allow = !sim_is_allow;
                    break;
                case sf::Keyboard::T:
                    try
                    {
                        field.calc_simulation_step();
                    }
                    catch(const std::exception& e)
                    {
                        std::cerr << e.what() << std::endl;
                    }
                    std::cout << sim_step_num++ << std::endl;
                    break;
                case sf::Keyboard::Period:
                    if (sim_speed == 0)
                        sim_is_allow = true;
                    sim_speed++;
                    break;
                case sf::Keyboard::Comma:
                    if (sim_speed == 1)
                        sim_is_allow = false;
                    if (sim_speed != 0)
                        sim_speed--;
                    break;
                case sf::Keyboard::LBracket:
                {
                    std::string file_name("sim_save_" + std::to_string(std::time(0) % 10000000) + ".txt");
                    std::ofstream out(file_name);
                    out << sim_step_num << " ";
                    out << field.save();
                    break;
                }
                case sf::Keyboard::RBracket:
                {
                    std::ifstream in("sim_save.txt");
                    if (in.is_open())
                    {
                        std::stringstream data;
                        std::string buff;
                        while (std::getline(in, buff))
                        {
                            data << buff;
                        };

                        data >> sim_step_num;
                        field.load(data);
                    }
                    break;
                }
                default:
                    break;
                }
                break;
            case sf::Event::KeyReleased:
                if (event.key.code == sf::Keyboard::R)
                {
                    sim_is_allow = false;
                }
                break;
            default:
                break;
            }
        }

        
        if (sim_is_allow)
        {
            for (int i = 0; i < sim_speed; ++i)
            {
                field.calc_simulation_step();
                const float speed = sim_speed / (cur_time.asSeconds() - prev_time.asSeconds());
                std::cout << sim_step_num++ << ", speed: " << speed << std::endl;
            }
        }

        view.update(dt);
        field.update(dt);

        prev_time = cur_time;

        window.clear();
        window.setView(view.get_view());
        window.draw(field);
        window.display();
    }

    return 0;
}