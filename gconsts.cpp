#include "gconsts.h"



// private:

    bool         LSGConsts::m_is_custom_seed = false;
    long long    LSGConsts::m_seed           = 1980;
    sf::Vector2i LSGConsts::m_window_size    = {1300, 700};
    std::string  LSGConsts::m_program_tile   = "Life Simulation by Nikitka <3";

    int LSGConsts::m_killing_column_size     = 5;
    int LSGConsts::m_killing_column_duration = 5;
    int LSGConsts::m_killing_column_pause    = 5;
    int LSGConsts::m_killed_lay_from         = 0;
    int LSGConsts::m_killed_lay_to           = 3;

    float LSGConsts::m_dnacmd_photosynthesis_rand_freq      = 1.0f;
    float LSGConsts::m_dnacmd_menerogenesis_rand_freq       = 1.0f;
    float LSGConsts::m_dnacmd_move_rand_freq                = 1.0f;
    float LSGConsts::m_dnacmd_attack_rand_freq              = 1.0f;
    float LSGConsts::m_dnacmd_eat_pollut_rand_freq          = 0.0f; // 1.0f
    float LSGConsts::m_dnacmd_change_dir_rand_freq          = 1.0f;
    float LSGConsts::m_dnacmd_goto_rand_freq                = 1.0f;
    float LSGConsts::m_dnacmd_give_rand_freq                = 1.0f;
    float LSGConsts::m_dnacmd_devide_rand_freq              = 1.0f;
    float LSGConsts::m_dnacmd_create_armor_rand_freq        = 1.0f;
    int   LSGConsts::m_dnacmd_goto_max_depth                = 10;
    int   LSGConsts::m_dnacmd_random_value_max              = 1000;

    float LSGConsts::m_dna_mut_insert_new_branch_rand_freq  = 2.0f;
    float LSGConsts::m_dna_mut_insert_codon_rand_freq       = 2.0f;
    float LSGConsts::m_dna_mut_erase_codon_rand_freq        = 2.0f;
    float LSGConsts::m_dna_mut_randomize_codon_rand_freq    = 2.0f;
    float LSGConsts::m_dna_mut_bind_codon_rand_freq         = 2.0f;

    float LSGConsts::m_create_codon_data_rand_freq  = 1.0f;
    float LSGConsts::m_create_codon_if_rand_freq    = 1.0f;

    int LSGConsts::m_cell_mutation_chance    = 6;
    int LSGConsts::m_cell_age_factor         = 1000;
    int LSGConsts::m_cell_rotation_by_chance = 4;
    int LSGConsts::m_cell_max_energy         = 1000;
    int LSGConsts::m_cell_max_minerals       = 1000;
    int LSGConsts::m_cell_max_armor          = 1000;
    int LSGConsts::m_cell_pollut_coeff_die   = 10000; // 900

    int      LSGConsts::m_cell_const_energy_dec         = 1;
    int      LSGConsts::m_cell_mengen_min_minerals      = 10;
    int      LSGConsts::m_cell_mengen_energy_inc        = 9;
    float    LSGConsts::m_cell_mineral_armor_coef       = 2.0f;
    float    LSGConsts::m_cell_mineral_photo_bonus      = 0.1f;
    int      LSGConsts::m_cell_attack_cost              = 1;
    float    LSGConsts::m_cell_attack_efficiency        = 0.75f;
    int      LSGConsts::m_cell_attack_energy_inc        = 0;
    float    LSGConsts::m_cell_armor_effiicency_c1      = 1.1f;
    float    LSGConsts::m_cell_armor_effiicency_c2      = 0.5f;
    int      LSGConsts::m_cell_armor_cost               = 10;
    float    LSGConsts::m_cell_armor_move_debuff        = 0.25f;
    float    LSGConsts::m_cell_armor_photo_debuff       = 0.25f;
    float    LSGConsts::m_cell_organic_eat_efficiency   = 1.0f;
    int      LSGConsts::m_cell_organic_energy_inc       = 0;
    int      LSGConsts::m_cell_organic_after_death_min  = 10;
    int      LSGConsts::m_cell_pollut_min_to_eat        = 20;
    int      LSGConsts::m_cell_pollut_energy_inc        = 10;
    float    LSGConsts::m_cell_pollut_after_death       = 0.5;
    float    LSGConsts::m_cell_devide_parent_frac       = 0.5f;
    int      LSGConsts::m_cell_devide_auto_border       = 500;
    int      LSGConsts::m_cell_devide_action_border     = 100;
    int      LSGConsts::m_cell_devide_cost              = 50;

    sf::Color    LSGConsts::m_cell_color_when_appears   = {255, 255, 255, 255};
    sf::Color    LSGConsts::m_cell_color_angry          = {255, 0, 0, 255};
    sf::Color    LSGConsts::m_cell_color_phtss          = {0, 255, 0, 255};
    sf::Color    LSGConsts::m_cell_color_miner          = {0, 0, 255, 255};
    sf::Color    LSGConsts::m_cell_color_pollut         = {0, 0, 0, 255};
    float        LSGConsts::m_cell_color_blend_factor   = 0.2f;

    sf::Color    LSGConsts::m_field_color_sky           = {60, 175, 255, 255};
    sf::Color    LSGConsts::m_field_color_depth         = {0, 30, 80, 255};
    sf::Color    LSGConsts::m_field_color_organic       = {170, 170, 170, 255};
    sf::Vector2i LSGConsts::m_field_size                = {200, 100};
    int          LSGConsts::m_field_num_of_segments     = 10;
    int          LSGConsts::m_field_light_level_max     = 7;
    int          LSGConsts::m_field_light_max_depth     = 6;
    int          LSGConsts::m_field_minerals_level_max  = 3;
    int          LSGConsts::m_field_minerals_max_depth  = 6;
    int          LSGConsts::m_field_pollution_max       = 1000;
    int          LSGConsts::m_field_minerals_max        = 1000;
    float *      LSGConsts::m_field_undercurrent_speed  = new float[10]
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };



    void LSGConsts::load_color(sf::Color &loaded, std::stringstream &in)
    {
        std::string buff;
        in >> buff >> buff;
        loaded.r = std::stoi(buff); in >> buff;
        loaded.g = std::stoi(buff); in >> buff;
        loaded.b = std::stoi(buff); in >> buff;
        loaded.a = std::stoi(buff);
    }

// public:
        
    void LSGConsts::load_from(std::stringstream &in)
    {
        std::string buff;
        in >> buff >> buff;
        m_is_custom_seed = std::stoi(buff); in >> buff >> buff;
        m_seed           = std::stoll(buff); in >> buff >> buff;
        m_window_size.x  = std::stoi(buff); in >> buff;
        m_window_size.y  = std::stoi(buff); in >> buff >> buff;

        m_killing_column_size     = std::stoi(buff); in >> buff >> buff;
        m_killing_column_duration = std::stoi(buff); in >> buff >> buff;
        m_killing_column_pause    = std::stoi(buff); in >> buff >> buff;
        m_killed_lay_from         = std::stoi(buff); in >> buff >> buff;
        m_killed_lay_to           = std::stoi(buff); in >> buff >> buff;
        
        m_dnacmd_photosynthesis_rand_freq     = std::stof(buff); in >> buff >> buff;
        m_dnacmd_menerogenesis_rand_freq      = std::stof(buff); in >> buff >> buff;
        m_dnacmd_move_rand_freq               = std::stof(buff); in >> buff >> buff;
        m_dnacmd_attack_rand_freq             = std::stof(buff); in >> buff >> buff;
        m_dnacmd_eat_pollut_rand_freq         = std::stof(buff); in >> buff >> buff;
        m_dnacmd_change_dir_rand_freq         = std::stof(buff); in >> buff >> buff;
        m_dnacmd_goto_rand_freq               = std::stof(buff); in >> buff >> buff;
        m_dnacmd_give_rand_freq               = std::stof(buff); in >> buff >> buff;
        m_dnacmd_devide_rand_freq             = std::stof(buff); in >> buff >> buff;
        m_dnacmd_create_armor_rand_freq       = std::stof(buff); in >> buff >> buff;
        m_dnacmd_goto_max_depth               = std::stoi(buff); in >> buff >> buff;
        m_dnacmd_random_value_max             = std::stoi(buff); in >> buff >> buff;
        
        m_dna_mut_insert_new_branch_rand_freq = std::stof(buff); in >> buff >> buff;
        m_dna_mut_insert_codon_rand_freq      = std::stof(buff); in >> buff >> buff;
        m_dna_mut_erase_codon_rand_freq       = std::stof(buff); in >> buff >> buff;
        m_dna_mut_randomize_codon_rand_freq   = std::stof(buff); in >> buff >> buff;
        m_dna_mut_bind_codon_rand_freq        = std::stof(buff); in >> buff >> buff;

        m_create_codon_data_rand_freq = std::stof(buff); in >> buff >> buff;
        m_create_codon_if_rand_freq   = std::stof(buff); in >> buff >> buff;

        m_cell_mutation_chance    = std::stoi(buff); in >> buff >> buff;
        m_cell_age_factor         = std::stoi(buff); in >> buff >> buff;
        m_cell_rotation_by_chance = std::stoi(buff); in >> buff >> buff;
        m_cell_max_energy         = std::stoi(buff); in >> buff >> buff;
        m_cell_max_minerals       = std::stoi(buff); in >> buff >> buff;
        m_cell_max_armor          = std::stoi(buff); in >> buff >> buff;
        m_cell_pollut_coeff_die   = std::stoi(buff); in >> buff >> buff;

        m_cell_const_energy_dec        = std::stoi(buff); in >> buff >> buff;
        m_cell_mengen_min_minerals     = std::stoi(buff); in >> buff >> buff;
        m_cell_mengen_energy_inc       = std::stoi(buff); in >> buff >> buff;
        m_cell_mineral_armor_coef      = std::stoi(buff); in >> buff >> buff;
        m_cell_mineral_photo_bonus     = std::stoi(buff); in >> buff >> buff;
        m_cell_attack_cost             = std::stoi(buff); in >> buff >> buff;
        m_cell_attack_efficiency       = std::stof(buff); in >> buff >> buff;
        m_cell_attack_energy_inc       = std::stoi(buff); in >> buff >> buff;
        m_cell_armor_effiicency_c1     = std::stoi(buff); in >> buff >> buff;
        m_cell_armor_effiicency_c2     = std::stoi(buff); in >> buff >> buff;
        m_cell_armor_cost              = std::stoi(buff); in >> buff >> buff;
        m_cell_armor_move_debuff       = std::stoi(buff); in >> buff >> buff;
        m_cell_armor_photo_debuff      = std::stoi(buff); in >> buff >> buff;
        m_cell_organic_eat_efficiency  = std::stof(buff); in >> buff >> buff;
        m_cell_organic_energy_inc      = std::stoi(buff); in >> buff >> buff;
        m_cell_organic_after_death_min = std::stoi(buff); in >> buff >> buff;
        m_cell_pollut_min_to_eat       = std::stoi(buff); in >> buff >> buff;
        m_cell_pollut_energy_inc       = std::stoi(buff); in >> buff >> buff;
        m_cell_pollut_after_death      = std::stof(buff); in >> buff >> buff;
        m_cell_devide_parent_frac      = std::stof(buff); in >> buff >> buff;
        m_cell_devide_auto_border      = std::stoi(buff); in >> buff >> buff;
        m_cell_devide_action_border    = std::stoi(buff); in >> buff >> buff;
        m_cell_devide_cost             = std::stoi(buff);

        load_color(m_cell_color_when_appears, in);
        load_color(m_cell_color_angry, in);
        load_color(m_cell_color_phtss, in);
        load_color(m_cell_color_miner, in);
        load_color(m_cell_color_pollut, in);
        in >> buff >> buff;
        m_cell_color_blend_factor      = std::stof(buff);

        load_color(m_field_color_sky, in);
        load_color(m_field_color_depth, in);
        load_color(m_field_color_organic, in);
        in >> buff >> buff;
        m_field_size.x             = std::stoi(buff); in >> buff;
        m_field_size.y             = std::stoi(buff); in >> buff >> buff;
        m_field_num_of_segments    = std::stoi(buff); in >> buff >> buff;
        m_field_light_level_max    = std::stoi(buff); in >> buff >> buff;
        m_field_light_max_depth    = std::stoi(buff); in >> buff >> buff;
        m_field_minerals_level_max = std::stoi(buff); in >> buff >> buff;
        m_field_minerals_max_depth = std::stoi(buff); in >> buff >> buff;
        m_field_pollution_max      = std::stoi(buff); in >> buff >> buff;
        m_field_minerals_max       = std::stoi(buff); in >> buff;
        for (int i = 0; i < m_field_num_of_segments; ++i)
        {
            in >> buff;
            m_field_undercurrent_speed[i] = std::stoi(buff);
        }
        in >> buff;
        if (buff != "ctrl")
            throw std::runtime_error("failed read consts file!");
    }