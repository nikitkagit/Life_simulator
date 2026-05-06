#include "cell.h"
#include "field.h"

#include <sstream>
#include <iostream>



// private:

    const sf::Color Cell::blend(sf::Color old_color, sf::Color additive)
    {
        return LSMath::linterp(additive, old_color, LSGConsts::cell_color_blend_factor(), 1.f);
    }
    
    sf::Vector2i Cell::int_to_target_pos(int dir) const
    {
        sf::Vector2i delta = {dir % 3 - 1, dir / 3 - 1};
        return m_field->calc_move_trajectory(m_position, delta);
    }
    
    void Cell::random_rotate()
    {
        if (rand() % LSGConsts::cell_rotation_by_chance() == 0)
        {
            if (rand() % 2 == 0)
                m_direction = LSMath::rotate(m_direction);
            else
                m_direction = LSMath::rotate_ccw(m_direction);
        }
    }
    
    void Cell::add_energy(int energy)
    {
        m_energy = std::min(m_energy + energy, LSGConsts::cell_max_energy());
    }

    void Cell::die()
    {
        if (
            m_energy <= 0 || m_field->get_pollution_level(m_position)
                >= LSGConsts::cell_pollut_coeff_die()
            )
        {
            m_is_dead = true;
        }
    }

    void Cell::do_dna_command()
    {
        DNACommand cmd;
        cmd = m_dna->get_cmd(m_field, this);
        
        switch (cmd.type)
        {
        case DNACommand::Photosynthesis:
        {
            int energy = m_field->get_light_level(get_position());
            energy = int(energy * std::pow(m_minerals, LSGConsts::cell_mineral_photo_bonus()));
            energy -= int(std::pow(m_armor, LSGConsts::cell_armor_photo_debuff()));
            if (energy > 0)
            {
                add_energy(energy);
                recalc_cell_color(cmd);
            }
            break;
        }
        case DNACommand::Menerogenesis:
        {
            if (m_minerals > LSGConsts::cell_mengen_min_minerals())
            {
                add_energy(LSGConsts::cell_mengen_energy_inc());
                m_minerals = std::max(0, m_minerals - LSGConsts::cell_mengen_min_minerals());
                recalc_cell_color(cmd);
            }
            break;
        }
        case DNACommand::Move:
        {
            sf::Vector2i target_pos = m_field->calc_move_trajectory(m_position, m_direction);
            bool cell_was_moved = m_field->move_cell(m_position, target_pos);
            if (cell_was_moved)
                set_position(target_pos);

            m_energy--;
            m_energy -= int(std::pow(m_armor, LSGConsts::cell_armor_move_debuff()));
            break;
        }
        case DNACommand::Attack:
        {
            sf::Vector2i target_pos = m_field->calc_move_trajectory(m_position, m_direction);
            Cell *target_cell = m_field->get_cell(target_pos);
            if (target_cell != nullptr && target_pos != m_position)
            {
                const int dm = m_minerals - target_cell->m_minerals;
                const int max_m = LSGConsts::field_minerals_max();
                const float f1 = std::pow(
                    1.0f - std::abs(dm) / float(max_m), 
                    LSGConsts::cell_mineral_armor_coef()
                    );
                const bool minerals_dont_mind = dm >= 0 || rand() / float(RAND_MAX) <= f1;
                const int da = m_armor - target_cell->m_armor;
                const float c1 = LSGConsts::cell_armor_effiicency_c1();
                const float c2 = LSGConsts::cell_armor_effiicency_c2();
                const float f2 = 1/(std::pow(c1, (-da) * c2) + 1.0f);
                const bool armor_dont_mind = rand() / float(RAND_MAX) <= f2;
                if (minerals_dont_mind && armor_dont_mind)
                {
                    const float f = LSGConsts::cell_attack_efficiency();
                    add_energy(std::max(0, int(target_cell->m_energy * f)));
                    add_energy(LSGConsts::cell_attack_energy_inc());
                    target_cell->m_energy = 0;
                    bool cell_was_killed = m_field->kill_cell(target_pos);
                    if (cell_was_killed)
                        recalc_cell_color(cmd);
                }
            }
            else
            {
                int organic = m_field->eat_organic(target_pos);
                if (organic > 0)
                {
                    add_energy(int(organic * LSGConsts::cell_organic_eat_efficiency()));
                    add_energy(LSGConsts::cell_organic_energy_inc());
                    recalc_cell_color(cmd);
                }
            }
            
            m_energy -= LSGConsts::cell_attack_cost();
            break;
        }
        case DNACommand::EatPollut:
        {
            sf::Vector2i target_pos = m_field->calc_move_trajectory(m_position, m_direction);
            if (m_field->get_pollution_level(target_pos) > LSGConsts::cell_pollut_min_to_eat())
            {
                add_energy(LSGConsts::cell_pollut_energy_inc());
                m_field->eat_pollition(target_pos, LSGConsts::cell_pollut_min_to_eat());
                recalc_cell_color(cmd);
            }
            
            m_energy--;
            break;
        }
        case DNACommand::ChangeDir:
        {
            if (cmd.data % 2 == 0)
                m_direction = LSMath::rotate(m_direction);
            else
                m_direction = LSMath::rotate_ccw(m_direction);
            break;
        }
        case DNACommand::GiveResource:
        {
            sf::Vector2i target_pos = int_to_target_pos(int((cmd.data % 8) * 1.25f));
            Cell *target_cell = m_field->get_cell(target_pos);
            if (target_cell != nullptr)
            {
                const int data_max = 100000;
                const float frac = (cmd.data % data_max) / float(data_max);
                target_cell->add_energy(int(m_energy * frac));
                m_energy -= int(m_energy * frac);
            }
            break;
        }
        case DNACommand::Devide:
        {
            if (m_energy >= LSGConsts::cell_devide_action_border())
            {
                sf::Vector2i target_pos = int_to_target_pos(int((cmd.data % 8) * 1.25f));
                bool was_devided = false;
                if (m_field->get_cell(target_pos) == nullptr)
                    was_devided = devide(target_pos);
                if (was_devided)
                    m_field->get_cell(target_pos)->m_dna->goto_cmd(cmd.data / 8);
            }
            break;
        }
        case DNACommand::CreateArmor:
        {
            if (m_energy > LSGConsts::cell_armor_cost() && m_armor < LSGConsts::cell_max_armor())
            {
                m_energy -= LSGConsts::cell_armor_cost();
                m_armor++;
            }
            break;
        }
        }
        m_dna->next_cmd();
    }
    
    void Cell::collect_minerals()
    {
        m_minerals += m_field->get_minerals_level(m_position);
        m_minerals = std::min(LSGConsts::cell_max_minerals(), m_minerals);

        if (m_field->get_minerals_level(m_position) > m_minerals)
        {
            m_minerals++;
            m_field->eat_minerals(m_position, 1);
        }
        m_minerals = std::min(LSGConsts::cell_max_minerals(), m_minerals);
    }
    
    void Cell::recalc_cell_color(DNACommand cmd)
    {
        switch (cmd.type)
        {
        case DNACommand::Photosynthesis:
            m_color = blend(m_color, LSGConsts::cell_color_phtss());
            break;
        case DNACommand::Menerogenesis:
            m_color = blend(m_color, LSGConsts::cell_color_miner());
            break;
        case DNACommand::Attack:
            m_color = blend(m_color, LSGConsts::cell_color_angry());
            break;
        case DNACommand::EatPollut:
            m_color = blend(m_color, LSGConsts::cell_color_pollut());
            break;
        }
        update_shape_color();
    }
    
    void Cell::update_shape_color()
    {
        switch (m_display_mode)
        {
        case DisplayMode::Normal:
            m_shape.setFillColor(m_color);
            break;
        case DisplayMode::Energy:
        {
            m_shape.setFillColor(LSMath::linterp(
                LSGConsts::cell_display_color_energy(),
                LSGConsts::cell_display_color_empty(),
                m_energy / float(LSGConsts::cell_max_energy()),
                1.0f
                ));
            break;
        }
        case DisplayMode::Mineral:
            m_shape.setFillColor(LSMath::linterp(
                LSGConsts::cell_display_color_mineral(),
                LSGConsts::cell_display_color_empty(),
                m_minerals / float(LSGConsts::cell_max_minerals()),
                1.0f
                ));
            break;
        case DisplayMode::Armor:
            m_shape.setFillColor(LSMath::linterp(
                LSGConsts::cell_display_color_armor(),
                LSGConsts::cell_display_color_empty(),
                m_armor / float(LSGConsts::cell_max_armor()),
                1.0f
                ));
            break;
        case DisplayMode::Age:
            m_shape.setFillColor(LSMath::linterp(
                LSGConsts::cell_display_color_age(),
                LSGConsts::cell_display_color_empty(),
                std::min(1.0f, m_energy / float(3 * LSGConsts::cell_age_factor())),
                1.0f
                ));
            break;
        }
    }
    
    void Cell::recalc_shape_position()
    {
        const float tsize = LSGConsts::tile_size();
        m_shape.setPosition({m_position.x * tsize, m_position.y * tsize});
    }
    
    void Cell::mutate()
    {
        if (rand() % LSGConsts::cell_mutation_chance() == 0)
            m_dna->mutate();
    }
    
    void Cell::grow_old()
    {
        m_age++;
        if (m_age % LSGConsts::cell_age_factor() == 0)
            m_dna->grow_old();
    }
    
    bool Cell::devide(sf::Vector2i position)
    {
        if (m_energy > LSGConsts::cell_devide_cost() + 1)
        {
            m_energy -= LSGConsts::cell_devide_cost();
            const int parent_energy = int(m_energy * LSGConsts::cell_devide_parent_frac());
            const int child_energy = m_energy - parent_energy;
            const bool was_cloned = m_field->clone_cell(position, this);
            if (was_cloned)
            {
                m_field->get_cell(position)->m_energy = child_energy;
                m_field->get_cell(position)->m_minerals /= 2;
                m_energy = parent_energy;
                m_minerals /= 2;
            }
            return was_cloned;
        }
        else
            return false;
    }
    
    void Cell::devide()
    {
        if (
            m_energy > LSGConsts::cell_devide_auto_border()
            && m_age < LSGConsts::cell_age_factor()
        )
        {
            if (m_energy > 1)
            {
                std::vector<sf::Vector2i> vacant_places;
                m_field->prepare_all_neighbours(this, [this, &vacant_places](sf::Vector2i pos){
                    if (this->m_field->get_cell(pos) == nullptr)
                        vacant_places.push_back(pos);
                });

                if (!vacant_places.empty())
                {
                    sf::Vector2i target_place = vacant_places[rand() % vacant_places.size()];
                    devide(target_place);
                }
            }
        }
    }
    
    void Cell::pollute()
    {
        sf::Vector2i target_pos = m_field->calc_move_trajectory(m_position, m_direction);
        m_field->add_pollution(target_pos, 1);
    }

// public:

    Cell::Cell(
        DNA *dna, Field *field,
        sf::Vector2i position, sf::Vector2i direction,
        int energy, int minerals, DisplayMode display_mode
        ) :
        m_dna(dna),
        m_field(field),

        m_position(),
        m_direction(direction),
        m_energy(energy),
        m_minerals(minerals),
        m_is_dead(false),
        m_age(0),
        m_armor(0),

        m_shape(),
        m_color(LSGConsts::cell_color_when_appears()),
        m_display_mode()
    {
        m_shape.setSize({LSGConsts::tile_size(), LSGConsts::tile_size()});
        set_display_mode(display_mode);
        set_position(position);
        random_rotate();
        mutate();
    }

    Cell::~Cell()
    {
        m_field->add_pollution(m_position, int(m_energy * LSGConsts::cell_pollut_after_death()));
        m_field->add_minerals(m_position, m_minerals);
        delete m_dna;
    }

    void Cell::calc_step()
    {
        m_energy -= LSGConsts::cell_const_energy_dec();
        m_age++;
        pollute();
        collect_minerals();
        do_dna_command();
        die();
        devide();
    }
    
    bool Cell::is_dead() const
    {
        return m_is_dead;
    }
    


    sf::Vector2i Cell::get_position() const {return m_position;}
    
    void Cell::set_position(sf::Vector2i target_pos)
    {
        m_position = target_pos;
        recalc_shape_position();
    }
    
    int Cell::get_energy() const {return m_energy;}
    int Cell::get_minerals() const {return m_minerals;}
    
    Cell * Cell::clone(sf::Vector2i target_position) const
    {
        DNA *copied = m_dna->copy();
        return new Cell(copied, m_field, target_position, m_direction, m_energy, m_minerals, m_display_mode);
    }
    
    void Cell::set_display_mode(DisplayMode mode)
    {
        m_display_mode = mode;
        update_shape_color();
    }

    void Cell::draw(sf::RenderTarget& target, sf::RenderStates states) const
    {
        target.draw(m_shape, states);
    }
    
    std::string Cell::print() const
    {
        std::stringstream data;
        const sf::Color color = m_shape.getFillColor();
        data << "Position: (" << m_position.x << "; " << m_position.y << ")\n"
            << "Age: " << m_age << '\n'
            << "Armor: " << m_armor << '\n'
            << "Energy: " << m_energy << '\n'
            << "Minerals: " << m_minerals << '\n'
            << "Is dead: " << (m_is_dead ? "true" : "false") << '\n'
            << "Direction: (" << m_direction.x << ", " << m_direction.y << ")" << '\n'
            << "Pollution: " << m_field->get_pollution_level(m_position) << '\n'
            << "Color: r" << int(color.r) << ", g" << int(color.g)
            << ", b" << int(color.b) << ", a" << int(color.a) << '\n'
            << "_=_=_=_=_=_=_=_=_=_=_=_=_=_=_=_=_=_=_DNA_=_=_=_=_=_=_=_=_=_=_=_=_=_=_=_=_=_=_\n";
        data << m_dna->print();
        return data.str();
    }
    
    std::string Cell::save() const
    {
        std::stringstream data;
        data << m_position.x << " " << m_position.y << " " << m_age << " "
            << m_armor << " "
            << m_energy << " " << m_minerals << " " << int(m_is_dead) << " "
            << m_direction.x << " " << m_direction.y << " ";
        const sf::Color color = m_shape.getFillColor();
        data << int(color.r) << " " << int(color.g) << " " << int(color.b) << " " << int(color.a) << " ";
        data << m_dna->save();
        return data.str();
    }

    void Cell::load(std::stringstream &data)
    {
        std::string buff;
        sf::Vector2i pos;
        data >> buff;
        pos.x = std::stoi(buff);
        data >> buff;
        pos.y = std::stoi(buff);
        set_position(pos);
        data >> buff;
        m_age = std::stoi(buff);
        data >> buff;
        m_armor = std::stoi(buff);
        data >> buff;
        m_energy = std::stoi(buff);
        data >> buff;
        m_minerals = std::stoi(buff);
        data >> buff;
        m_is_dead = bool(std::stoi(buff));
        data >> buff;
        m_direction.x = int(std::stoi(buff));
        data >> buff;
        m_direction.y = int(std::stoi(buff));
        sf::Color color;
        data >> buff;
        color.r = char(std::stoi(buff));
        data >> buff;
        color.g = char(std::stoi(buff));
        data >> buff;
        color.b = char(std::stoi(buff));
        data >> buff;
        color.a = char(std::stoi(buff));
        m_shape.setFillColor(color);
        m_dna->load(data);
    }