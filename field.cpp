#include "field.h"



// private:

    const int Field::get_segment_number(sf::Vector2i position) const
    {
        return int(position.y / float(segment_size()));
    }
    
    sf::Vector2i Field::get_tile_under_mouse(bool &exists) const
    {
        const float tsize = LSGConsts::tile_size();
        sf::Vector2f m_pos = m_window->mapPixelToCoords(sf::Mouse::getPosition(*m_window));
        exists = !(
            m_pos.x < 0.f || m_pos.y < 0.f
            || m_pos.x > field_size().x * tsize
            || m_pos.y > field_size().y * tsize
            );
        return {int(m_pos.x / tsize), int(m_pos.y / tsize)};
    }
    
    void Field::update_selected_tile_status()
    {
        bool tile_exists;
        sf::Vector2i tile = get_tile_under_mouse(tile_exists);
        if (tile_exists)
            m_mouse_selected_tile = tile;
        else
            m_mouse_state = SelectingState::None;
    }
    
    void Field::kill_cell_and_place_organic(sf::Vector2i pos)
    {
        m_organic[pos.x][pos.y] = std::max(
            LSGConsts::cell_organic_after_death_min(),
            m_field[pos.x][pos.y]->get_energy()
            );
        this->kill_cell(pos);
    }
    
    void Field::clear_cell_field()
    {
        for (int i = 0; i < field_size().x; ++i)
            for (int j = 0; j < field_size().y; ++j)
                if (m_field[i][j] != nullptr)
                {
                    delete m_field[i][j];
                    m_field[i][j] = nullptr;
                }
    }

    void Field::kill_layers(int from, int to)
    {
        const int s_size = segment_size();
        for (int i = 0; i < field_size().x; ++i)
            for (int j = s_size * from; j < s_size * (to + 1); ++j)
                if (m_field[i][j] != nullptr)
                    this->kill_cell({i, j});
    }
    
    void Field::kill_columns(int column_size, int duration, int pause)
    {
        for (int i = 0; i < field_size().x; ++i)
            if ((i - pause) % (column_size + duration) < column_size && i >= pause)
                for (int j = 0; j < field_size().y; ++j)
                    if (m_field[i][j] != nullptr)
                        this->kill_cell({i, j});
    }

    void Field::move_lays()
    {
        for (int lay = 0; lay < num_of_segments(); ++lay)
        {
            m_undercurrent[lay] += m_undercurrent_speed[lay];
            while (m_undercurrent[lay] > 1.f || m_undercurrent[lay] < -1.f)
            {
                const bool in_rev_order = m_undercurrent[lay] < 0;
                m_undercurrent[lay] -= in_rev_order ? -1.f : 1.f;
                const int s_size = segment_size();
                const int start_x_pos = rand() % field_size().x;
                const sf::Vector2i dir = {1 - 2 * in_rev_order, 0};
                for (int i = 0; i < field_size().x; ++i)
                {
                    int x = (start_x_pos + i) % field_size().x;
                    x = (1 - in_rev_order) * (field_size().x - 1 - x) + in_rev_order * x;

                    for (int j = s_size * lay; j < s_size * (lay + 1); ++j)
                        if (m_field[x][j] != nullptr)
                        {
                            const sf::Vector2i target_pos = calc_move_trajectory({x, j}, dir);
                            bool was_drifted = this->move_cell({x, j}, target_pos);
                            if (was_drifted)
                                m_field[target_pos.x][target_pos.y]->set_position(target_pos);
                        }
                        else if (m_organic[x][j] > 0)
                        {
                            const sf::Vector2i target_pos = calc_move_trajectory({x, j}, dir);
                            bool was_drifted = this->move_organic({x, j}, target_pos);
                        }
                }
            }
        }
    }
    
    bool Field::move_organic(sf::Vector2i from, sf::Vector2i to)
    {
        if (m_field[to.x][to.y] == nullptr && m_organic[to.x][to.y] == 0)
        {
            m_organic[to.x][to.y] = m_organic[from.x][from.y];
            m_organic[from.x][from.y] = 0;
            return true;
        }
        else
        {
            return false;
        }
    }

// public:

    Field::Field(const sf::RenderWindow *window) :
        m_field(new Cell**[field_size().x]),
        m_cell_paused(new bool*[field_size().x]),
        m_organic(new int*[field_size().x]),
        m_field_prop(new FieldProperty*[field_size().x]),
        m_undercurrent(new float[num_of_segments()]),
        m_undercurrent_speed(new float[num_of_segments()]),

        m_mouse_selected_tile(),
        m_mouse_state(SelectingState::None),
        m_indicated_tile(),
        m_tile_is_indicating(false),

        m_window(window),
        m_organic_sample({LSGConsts::tile_size(), LSGConsts::tile_size()}),
        m_display_mode(Cell::DisplayMode::Normal)
    {
        for (int i = 0; i < field_size().x; ++i)
        {
            m_field[i] = new Cell*[field_size().y];
            m_cell_paused[i] = new bool[field_size().y];
            m_organic[i] = new int[field_size().y];
            m_field_prop[i] = new FieldProperty[field_size().y];
            for (int j = 0; j < field_size().y; ++j)
            {
                m_field[i][j] = nullptr;
                m_cell_paused[i][j] = false;
                m_organic[i][j] = 0;
                m_field_prop[i][j].minerals = 0;
                m_field_prop[i][j].pollution = 0;
            }
        }
        for (int i = 0; i < num_of_segments(); ++i)
        {
            m_undercurrent[i] = 0.f;
            m_undercurrent_speed[i] = LSGConsts::field_undercurrent_speed()[i];
        }

        m_field[field_size().x / 2][0]
            = new Cell(new DNA(), this, {field_size().x / 2, 0}, {1, 0}, 10, 0, Cell::DisplayMode::Normal);

        m_organic_sample.setFillColor(LSGConsts::field_color_organic());
        m_organic_sample.setPosition({0, 0});
    }

    Field::~Field()
    {
        clear_cell_field();

        for (int i = 0; i < field_size().x; ++i)
        {
            delete[] m_field[i];
            delete[] m_cell_paused[i];
            delete[] m_field_prop[i];
            delete[] m_organic[i];
        }
        delete[] m_field;
        delete[] m_cell_paused;
        delete[] m_field_prop;
        delete[] m_organic;
        delete[] m_undercurrent;
        delete[] m_undercurrent_speed;
    }



    const Cell * Field::get_cell(sf::Vector2i pos) const {return m_field[pos.x][pos.y];}
    const int Field::get_pollution_level(sf::Vector2i pos) const
    {
        return m_field_prop[pos.x][pos.y].pollution;
    }

    const int Field::get_light_level(sf::Vector2i position) const
    {
        const int s_num = get_segment_number(position);
        const int max = LSGConsts::field_light_max_depth();
        return std::round(
            LSGConsts::field_light_level_max()
            * std::max(0, max - s_num)
            / float(max)
            );
    }

    const int Field::get_minerals_level(sf::Vector2i position) const
    {
        const int s_num = num_of_segments() - 1 - get_segment_number(position);
        const int max = LSGConsts::field_minerals_max_depth();
        return std::round(
            LSGConsts::field_minerals_level_max()
            * std::max(0, max - s_num)
            / float(max)
            );
    }

    void Field::prepare_all_neighbours(const Cell *entity, std::function<void(const Cell*)> prepare) const
    {
        this->prepare_all_neighbours(entity, [this, &prepare](sf::Vector2i pos){
            prepare(this->get_cell(pos));
        });
    }

    void Field::prepare_all_neighbours(const Cell *entity, std::function<void (sf::Vector2i)> prepare) const
    {
        const sf::Vector2i pos = entity->get_position();
        int left_coord = (pos.x + field_size().x - 1) % field_size().x;
        int right_coord = (pos.x + 1) % field_size().x;
        int upper_coord = pos.y - 1;
        int lower_coord = pos.y + 1;

        prepare({right_coord, pos.y});

        if (lower_coord < field_size().y)
        {
            prepare({right_coord, lower_coord});
            prepare({pos.x, lower_coord});
            prepare({left_coord, lower_coord});
        }

        prepare({left_coord, pos.y});

        if (upper_coord >= 0)
        {
            prepare({left_coord, upper_coord});
            prepare({pos.x, upper_coord});
            prepare({right_coord, upper_coord});
        }
    }
    
    sf::Vector2i Field::calc_move_trajectory(sf::Vector2i old_pos, sf::Vector2i delta) const
    {
        return {
            (old_pos.x + field_size().x + delta.x) % field_size().x,
            std::max(0, std::min(field_size().y - 1, old_pos.y + delta.y))
            };
    }
    
    Cell * Field::get_cell(sf::Vector2i pos)
    {
        return m_field[pos.x][pos.y];
    }
    
    bool Field::move_cell(sf::Vector2i old_pos, sf::Vector2i new_pos)
    {
        if (m_field[new_pos.x][new_pos.y] == nullptr && m_organic[new_pos.x][new_pos.y] == 0)
        {
            m_field[new_pos.x][new_pos.y] = m_field[old_pos.x][old_pos.y];
            m_cell_paused[new_pos.x][new_pos.y] = true;
            m_field[old_pos.x][old_pos.y] = nullptr;
            return true;
        }
        else
        {
            return false;
        }
    }
    
    bool Field::kill_cell(sf::Vector2i pos)
    {
        if (m_field[pos.x][pos.y] != nullptr)
        {
            delete m_field[pos.x][pos.y];
            m_field[pos.x][pos.y] = nullptr;
            return true;
        }
        else
        {
            return false;
        }
    }
    
    int Field::eat_organic(sf::Vector2i pos)
    {
        int organic = m_organic[pos.x][pos.y];
        m_organic[pos.x][pos.y] = 0;
        return organic;
    }
    
    void Field::add_pollution(sf::Vector2i pos, int pollution)
    {
        m_field_prop[pos.x][pos.y].pollution = std::min(
            m_field_prop[pos.x][pos.y].pollution + pollution,
            LSGConsts::field_pollution_max()
            );
    }
    
    void Field::add_minerals(sf::Vector2i pos, int minerals)
    {
        m_field_prop[pos.x][pos.y].minerals = std::min(
            m_field_prop[pos.x][pos.y].minerals + minerals,
            LSGConsts::field_minerals_max()
            );
    }
    
    void Field::eat_pollition(sf::Vector2i pos, int pollution)
    {
        m_field_prop[pos.x][pos.y].pollution = std::max(
            m_field_prop[pos.x][pos.y].pollution - pollution, 0
            );
    }

    void Field::eat_minerals(sf::Vector2i pos, int minerals)
    {
        m_field_prop[pos.x][pos.y].minerals = std::max(
            m_field_prop[pos.x][pos.y].minerals - minerals, 0
            );
    }
    
    bool Field::clone_cell(sf::Vector2i pos, Cell *sample)
    {
        if (m_field[pos.x][pos.y] == nullptr && m_organic[pos.x][pos.y] == 0)
        {
            m_field[pos.x][pos.y] = sample->clone(pos);
            m_cell_paused[pos.x][pos.y] = true;
            return true;
        }
        else
            return false;
    }
    
    void Field::calc_simulation_step()
    {
        move_lays();

        for (int i = 0; i < field_size().x; ++i)
            for (int j = 0; j < field_size().y; ++j)
                m_cell_paused[i][j] = false;

        bool is_in_forward_hor = rand() % 2;
        bool is_in_forward_vert = rand() % 2;
        for (int i = 0; i < field_size().x; ++i)
            for (int j = 0; j < field_size().y; ++j)
            {
                int x = (1 - is_in_forward_hor) * (field_size().x - 1 - i) + is_in_forward_hor * i;
                int y = (1 - is_in_forward_vert) * (field_size().y - 1 - j) + is_in_forward_vert * j;
                if (m_field[x][y] != nullptr)
                {
                    if (m_field[x][y]->is_dead())
                        this->kill_cell_and_place_organic({x, y});
                    else if (!m_cell_paused[x][y])
                        m_field[x][y]->calc_step();
                }
            }
    }
    
    void Field::set_undercurrent(int lay, int strength)
    {
        m_undercurrent[lay] = strength;
    }

    void Field::on_event(const sf::Event &event)
    {

        switch (event.type)
        {
        case sf::Event::KeyPressed:
            switch (event.key.code)
            {
            case sf::Keyboard::C:
                kill_columns(
                    LSGConsts::killing_column_size(),
                    LSGConsts::killing_column_duration(),
                    LSGConsts::killing_column_pause()
                    );
                break;
            case sf::Keyboard::K:
                kill_layers(
                    LSGConsts::killed_lay_from(),
                    LSGConsts::killed_lay_to()
                    );
                break;
            case sf::Keyboard::P:
                m_mouse_state = SelectingState::Print;
                update_selected_tile_status();
                break;
            case sf::Keyboard::O:
                m_mouse_state = SelectingState::Save;
                update_selected_tile_status();
                break;
            case sf::Keyboard::L:
                m_mouse_state = SelectingState::Load;
                update_selected_tile_status();
                break;
            case sf::Keyboard::I:
            {
                m_tile_is_indicating = !m_tile_is_indicating;
                if (m_tile_is_indicating)
                {
                    std::cout << "Please, enter needed tile coordinates:" << std::endl;
                    std::cin >> m_indicated_tile.x >> m_indicated_tile.y;
                }
                break;
            }
            case sf::Keyboard::Tab:
            {
                m_display_mode = Cell::DisplayMode(
                    (int(m_display_mode) + 1) % int(Cell::DisplayMode::ENUM_SIZE)
                    );
                for (int i = 0; i < field_size().x; ++i)
                    for (int j = 0; j < field_size().y; ++j)
                        if (m_field[i][j] != nullptr)
                            m_field[i][j]->set_display_mode(m_display_mode);
                break;
            }
            }
            break;
        case sf::Event::KeyReleased:
            switch (event.key.code)
            {
            case sf::Keyboard::P:
                if (m_mouse_state == SelectingState::Print)
                    m_mouse_state = SelectingState::None;
                break;
            case sf::Keyboard::O:
                if (m_mouse_state == SelectingState::Save)
                    m_mouse_state = SelectingState::None;
                break;
            case sf::Keyboard::L:
                if (m_mouse_state == SelectingState::Load)
                    m_mouse_state = SelectingState::None;
                break;
            }
            break;
        case sf::Event::MouseButtonPressed:
            if (event.mouseButton.button == sf::Mouse::Left)
            {
                const sf::Vector2i sel_tile = m_mouse_selected_tile;
                switch (m_mouse_state)
                {
                case SelectingState::Print:
                {
                    if (m_field[sel_tile.x][sel_tile.y] != nullptr)
                    {
                        std::string cell_repr = m_field[sel_tile.x][sel_tile.y]->print();
                        std::stringstream file_name;
                        file_name << "cell_" << sel_tile.x << "_" << sel_tile.y
                            << "_" << time(0) % 10000000 << ".txt";
                        std::ofstream out(file_name.str());
                        out << cell_repr;
                    }
                    break;
                }
                case SelectingState::Save:
                    if (m_field[sel_tile.x][sel_tile.y] != nullptr)
                    {
                        std::string cell_data = m_field[sel_tile.x][sel_tile.y]->save();
                        std::stringstream file_name;
                        file_name << "cell_data_" << sel_tile.x << "_" << sel_tile.y
                            << "_" << time(0) % 10000000 << ".txt";
                        std::ofstream out(file_name.str());
                        out << cell_data;
                    }
                    break;
                case SelectingState::Load:
                    const sf::Vector2i sel_tile = m_mouse_selected_tile;
                    std::ifstream in("cell_brush.txt");
                    if (in.is_open())
                    {
                        Cell *&loaded_cell_ptr = m_field[sel_tile.x][sel_tile.y];
                        if (loaded_cell_ptr == nullptr)
                        {
                            loaded_cell_ptr = new Cell(new DNA(), this, {0, 0}, {0, 0}, 0, 0, m_display_mode);
                        }
                        std::stringstream data;
                        std::string buff;
                        while (std::getline(in, buff))
                        {
                            data << buff;
                        };
                        loaded_cell_ptr->load(data);
                        loaded_cell_ptr->set_position(sel_tile);
                    }
                    else
                        kill_cell(sel_tile);
                    break;
                }
            }
            break;
        }
    }
    
    void Field::update(const float dt)
    {
        if (
            sf::Keyboard::isKeyPressed(sf::Keyboard::P)
            || sf::Keyboard::isKeyPressed(sf::Keyboard::L)
            || sf::Keyboard::isKeyPressed(sf::Keyboard::O))
        {
            update_selected_tile_status();
        }
    }
    
    std::string Field::save() const
    {
        std::stringstream data;
        for (int i = 0; i < field_size().x; ++i)
            for (int j = 0; j < field_size().y; ++j)
                if (m_field[i][j] != nullptr)
                {
                    data << "cell " << m_field[i][j]->save();
                }
                else
                    data << "nullptr ";
        for (int i = 0; i < field_size().x; ++i)
            for (int j = 0; j < field_size().y; ++j)
                data << m_cell_paused[i][j] << " ";
        for (int i = 0; i < field_size().x; ++i)
            for (int j = 0; j < field_size().y; ++j)
            {
                data << m_field_prop[i][j].minerals << " ";
                data << m_field_prop[i][j].pollution << " ";
            }
        for (int i = 0; i < field_size().x; ++i)
            for (int j = 0; j < field_size().y; ++j)
            {
                data << m_organic[i][j] << " ";
            }
        return data.str();
    }
    
    void Field::load(std::stringstream &data)
    {
        clear_cell_field();

        std::string buff;
        for (int i = 0; i < field_size().x; ++i)
            for (int j = 0; j < field_size().y; ++j)
            {
                data >> buff;
                if (buff == "cell")
                {
                    m_field[i][j] = new Cell(new DNA(), this, {0, 0}, {0, 0}, 0, 0, m_display_mode);
                    m_field[i][j]->load(data);
                }
            }
        for (int i = 0; i < field_size().x; ++i)
            for (int j = 0; j < field_size().y; ++j)
            {
                data >> buff;
                m_cell_paused[i][j] = bool(std::stoi(buff));
            }
        for (int i = 0; i < field_size().x; ++i)
            for (int j = 0; j < field_size().y; ++j)
            {
                data >> buff;
                m_field_prop[i][j].minerals = int(std::stoi(buff));
                data >> buff;
                m_field_prop[i][j].pollution = int(std::stoi(buff));
            }
        for (int i = 0; i < field_size().x; ++i)
            for (int j = 0; j < field_size().y; ++j)
            {
                data >> buff;
                m_organic[i][j] = int(std::stoi(buff));
            }
    }

    std::string Field::print() const
    {
        std::stringstream data;
        for (int i = 0; i < field_size().x; ++i)
            for (int j = 0; j < field_size().y; ++j)
                if (m_field[i][j] != nullptr)
                {
                    data << m_field[i][j]->print() << '\n';
                }
                else
                    data << i << ", " << j << " - null\n";
        data << '\n';
        for (int i = 0; i < field_size().x; ++i)
            for (int j = 0; j < field_size().y; ++j)
            {
                data << i << ", " << j << ": ";
                data << m_cell_paused[i][j] << " ";
                data << m_field_prop[i][j].minerals << " ";
                data << m_field_prop[i][j].pollution << " ";
                data << m_organic[i][j] << "| ";
            }
        return data.str();
    }

    void Field::draw(sf::RenderTarget& target, sf::RenderStates states) const
    {
        const float tsize = LSGConsts::tile_size();
        sf::RectangleShape hor_field_segment({
            field_size().x * tsize,
            segment_size() * tsize
            });
        for (int i = 0; i < 10; ++i)
        {
            const sf::Color depth_color = LSGConsts::field_color_depth();
            const sf::Color color_sky = LSGConsts::field_color_sky();
            hor_field_segment.setFillColor(LSMath::linterp(depth_color, color_sky, i, 10));
            target.draw(hor_field_segment, states);
            hor_field_segment.move({0.f, tsize * segment_size()});
        }

        for (int i = 0; i < field_size().x; ++i)
            for (int j = 0; j < field_size().y; ++j)
                if (m_field[i][j] != nullptr)
                {
                    target.draw(*m_field[i][j], states);
                }
        const sf::Transform start_matrix = states.transform;
        for (int i = 0; i < field_size().x; ++i)
            for (int j = 0; j < field_size().y; ++j)
                if (m_organic[i][j] > 0)
                {
                    states.transform = start_matrix;
                    states.transform.translate({tsize * i, tsize * j});
                    target.draw(m_organic_sample, states);
                }
        states.transform = start_matrix;
        
        if (m_tile_is_indicating)
        {
            sf::RectangleShape indicating({tsize, tsize});
            indicating.setFillColor(sf::Color(0, 0, 0, 0));
            indicating.setOutlineThickness(0.3f);
            indicating.setOutlineColor(sf::Color::White);
            indicating.setPosition({
                m_indicated_tile.x * tsize,
                m_indicated_tile.y * tsize
                });
            target.draw(indicating, states);
        }
        
        if (m_mouse_state != SelectingState::None)
        {
            sf::RectangleShape highlight({tsize, tsize});
            highlight.setFillColor(sf::Color(0, 0, 0, 0));
            highlight.setOutlineThickness(0.1f);
            highlight.setPosition({
                m_mouse_selected_tile.x * tsize,
                m_mouse_selected_tile.y * tsize
                });
            switch (m_mouse_state)
            {
            case SelectingState::Print:
                highlight.setOutlineColor(sf::Color::Yellow);
                break;
            case SelectingState::Save:
                highlight.setOutlineColor(sf::Color::Magenta);
                break;
            case SelectingState::Load:
                highlight.setOutlineColor(sf::Color::Cyan);
                break;
            }
            target.draw(highlight, states);
        }
    }