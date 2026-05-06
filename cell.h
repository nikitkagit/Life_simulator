#ifndef H_LS_CELL
#define H_LS_CELL



#include <random>
#include <SFML/Graphics.hpp>

#include "gconsts.h"
#include "math.h"
#include "dna.h"



class Field;

class Cell : public sf::Drawable
{

public:

    enum class DisplayMode : char
    {
        Normal,
        Energy,
        Mineral,
        Armor,
        Age,

        ENUM_SIZE
    };


private:

    const sf::Color blend(sf::Color old_color, sf::Color additive);

    DNA *m_dna;
    Field *m_field;

    sf::Vector2i m_position;
    sf::Vector2i m_direction;
    int m_energy;
    int m_minerals;
    bool m_is_dead;
    int m_age;
    int m_armor;

    sf::RectangleShape m_shape;
    sf::Color m_color;
    DisplayMode m_display_mode;

    sf::Vector2i int_to_target_pos(int dir) const;

    void random_rotate();
    void add_energy(int energy);

    void die();
    void do_dna_command();
    void collect_minerals();
    void mutate();
    void grow_old();
    bool devide(sf::Vector2i position);
    void devide();
    void pollute();
    
    void recalc_cell_color(DNACommand cmd);
    void update_shape_color();
    void recalc_shape_position();

public:

    Cell(
        DNA *dna, Field *field,
        sf::Vector2i position, sf::Vector2i direction,
        int energy, int minerals, DisplayMode display_mode
        );
    ~Cell();

    void calc_step();
    bool is_dead() const;

    sf::Vector2i get_position() const;
    void set_position(sf::Vector2i target_pos);
    int get_energy() const;
    int get_minerals() const;
    int get_age() const {return m_age;};
    Cell * clone(sf::Vector2i target_position) const;

    void set_display_mode(DisplayMode mode);
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    std::string print() const;
    std::string save() const;
    void load(std::stringstream &data);

};



#endif // H_LS_CELL
