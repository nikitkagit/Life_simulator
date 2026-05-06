#ifndef H_LS_FIELD
#define H_LS_FIELD



#include <random>
#include <SFML/Graphics.hpp>
#include <functional>
#include <fstream>
#include <iostream>
#include <time.h>

#include "gconsts.h"
#include "math.h"
#include "cell.h"



class Field : public sf::Drawable
{
private:

    struct FieldProperty
    {
        int minerals;
        int pollution;
    };

    enum class SelectingState : char
    {
        None,
        Print,
        Save,
        Load
    };

    Cell ***m_field;
    bool **m_cell_paused;
    int **m_organic;
    FieldProperty **m_field_prop;
    float *m_undercurrent;
    float *m_undercurrent_speed;

    sf::Vector2i m_mouse_selected_tile;
    SelectingState m_mouse_state;
    sf::Vector2i m_indicated_tile;
    bool m_tile_is_indicating;
    
    const sf::RenderWindow *m_window;
    sf::RectangleShape m_organic_sample;
    Cell::DisplayMode m_display_mode;

    const int get_segment_number(sf::Vector2i position) const;
    sf::Vector2i get_tile_under_mouse(bool &exists) const;
     void update_selected_tile_status();
    static sf::Vector2i field_size() {return LSGConsts::field_size();};
    static int segment_size() {return LSGConsts::field_segment_size();};
    static int num_of_segments() {return LSGConsts::field_num_of_segments();};

    void kill_cell_and_place_organic(sf::Vector2i pos);
    void clear_cell_field();
    void kill_layers(int from, int to);
    void kill_columns(int column_size, int duration, int pause);
    void move_lays();
    bool move_organic(sf::Vector2i from, sf::Vector2i to);

public:

    Field(const sf::RenderWindow *window);
    ~Field();



    const Cell * get_cell(sf::Vector2i pos) const;
    const int get_pollution_level(sf::Vector2i pos) const;
    const int get_light_level(sf::Vector2i position) const;
    const int get_minerals_level(sf::Vector2i position) const;

    void prepare_all_neighbours(const Cell *entity, std::function<void (const Cell*)> prepare) const;
    void prepare_all_neighbours(const Cell *entity, std::function<void (sf::Vector2i)> prepare) const;

    sf::Vector2i calc_move_trajectory(sf::Vector2i old_pos, sf::Vector2i delta) const;
    Cell * get_cell(sf::Vector2i pos);
    bool move_cell(sf::Vector2i old_pos, sf::Vector2i new_pos);
    bool kill_cell(sf::Vector2i pos);
    int eat_organic(sf::Vector2i pos);
    void add_pollution(sf::Vector2i pos, int pollution); // turned off
    void add_minerals(sf::Vector2i pos, int minerals);
    void eat_pollition(sf::Vector2i pos, int pollution);
    void eat_minerals(sf::Vector2i pos, int minerals);
    bool clone_cell(sf::Vector2i pos, Cell *sample);

    void calc_simulation_step();
    void set_undercurrent(int lay, int strength);
    void on_event(const sf::Event &event);
    void update(const float dt);
    
    std::string save() const;
    void load(std::stringstream &data);
    std::string print() const;

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

};



#endif // H_LS_FIELD