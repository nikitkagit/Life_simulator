#ifndef H_LS_GCONSTS
#define H_LS_GCONSTS

#include <string>
#include <sstream>
#include <SFML/Graphics/Color.hpp>
#include <SFML/System/Vector2.hpp>



class LSGConsts
{

private:

    static bool         m_is_custom_seed;
    static long long    m_seed          ;
    static sf::Vector2i m_window_size   ;
    static std::string  m_program_tile  ;

    static int m_killing_column_size    ;
    static int m_killing_column_duration;
    static int m_killing_column_pause   ;
    static int m_killed_lay_from        ;
    static int m_killed_lay_to          ;
    
    static float m_dnacmd_photosynthesis_rand_freq      ;
    static float m_dnacmd_menerogenesis_rand_freq       ;
    static float m_dnacmd_move_rand_freq                ;
    static float m_dnacmd_attack_rand_freq              ;
    static float m_dnacmd_eat_pollut_rand_freq          ; // turned off
    static float m_dnacmd_change_dir_rand_freq          ;
    static float m_dnacmd_goto_rand_freq                ;
    static float m_dnacmd_give_rand_freq                ;
    static float m_dnacmd_devide_rand_freq              ;
    static float m_dnacmd_create_armor_rand_freq        ;
    static int   m_dnacmd_goto_max_depth                ;
    static int   m_dnacmd_random_value_max              ;
    
    static float m_dna_mut_insert_new_branch_rand_freq  ;
    static float m_dna_mut_insert_codon_rand_freq       ;
    static float m_dna_mut_erase_codon_rand_freq        ;
    static float m_dna_mut_randomize_codon_rand_freq    ;
    static float m_dna_mut_bind_codon_rand_freq         ;

    static float m_create_codon_data_rand_freq  ;
    static float m_create_codon_if_rand_freq    ;

    static int m_cell_mutation_chance   ;
    static int m_cell_age_factor        ;
    static int m_cell_rotation_by_chance;
    static int m_cell_max_energy        ;
    static int m_cell_max_minerals      ;
    static int m_cell_max_armor         ;
    static int m_cell_pollut_coeff_die  ;

    static int      m_cell_const_energy_dec         ;
    static int      m_cell_mengen_min_minerals      ;
    static int      m_cell_mengen_energy_inc        ;
    static float    m_cell_mineral_armor_coef       ;
    static float    m_cell_mineral_photo_bonus      ;
    static int      m_cell_attack_cost              ;
    static float    m_cell_attack_efficiency        ;
    static int      m_cell_attack_energy_inc        ;
    static float    m_cell_armor_effiicency_c1      ;
    static float    m_cell_armor_effiicency_c2      ;
    static int      m_cell_armor_cost               ;
    static float    m_cell_armor_move_debuff        ;
    static float    m_cell_armor_photo_debuff       ;
    static float    m_cell_organic_eat_efficiency   ;
    static int      m_cell_organic_energy_inc       ;
    static int      m_cell_organic_after_death_min  ;
    static int      m_cell_pollut_min_to_eat        ;
    static int      m_cell_pollut_energy_inc        ;
    static float    m_cell_pollut_after_death       ;
    static float    m_cell_devide_parent_frac       ;
    static int      m_cell_devide_auto_border       ;
    static int      m_cell_devide_action_border     ;
    static int      m_cell_devide_cost              ;

    static sf::Color    m_cell_color_when_appears   ;
    static sf::Color    m_cell_color_angry          ;
    static sf::Color    m_cell_color_phtss          ;
    static sf::Color    m_cell_color_miner          ;
    static sf::Color    m_cell_color_pollut         ;
    static float        m_cell_color_blend_factor   ;

    static sf::Color    m_field_color_sky           ;
    static sf::Color    m_field_color_depth         ;
    static sf::Color    m_field_color_organic       ;
    static sf::Vector2i m_field_size                ;
    static int          m_field_num_of_segments     ;
    static int          m_field_light_level_max     ;
    static int          m_field_light_max_depth     ;
    static int          m_field_minerals_level_max  ;
    static int          m_field_minerals_max_depth  ;
    static int          m_field_pollution_max       ;
    static int          m_field_minerals_max        ;
    static float *      m_field_undercurrent_speed  ;

    static void load_color(sf::Color &loaded, std::stringstream &in); 

public:

    static float        tile_size     (){return 1.0f;};
    static float        view_velocity (){return 1.f;};
    static float        view_zoom_vel (){return 2.f;};
    static bool         is_custom_seed(){return m_is_custom_seed;};
    static long long    seed          (){return m_seed;};
    static sf::Vector2i window_size   (){return m_window_size;};
    static std::string  program_tile  (){return m_program_tile;};

    static int killing_column_size    (){return m_killing_column_size;};
    static int killing_column_duration(){return m_killing_column_duration;};
    static int killing_column_pause   (){return m_killing_column_pause;};
    static int killed_lay_from        (){return m_killed_lay_from;};
    static int killed_lay_to          (){return m_killed_lay_to;};
    
    static float dnacmd_photosynthesis_rand_freq     (){return m_dnacmd_photosynthesis_rand_freq;};
    static float dnacmd_menerogenesis_rand_freq      (){return m_dnacmd_move_rand_freq;};
    static float dnacmd_move_rand_freq               (){return m_dnacmd_move_rand_freq;};
    static float dnacmd_attack_rand_freq             (){return m_dnacmd_attack_rand_freq;};
    static float dnacmd_eat_pollut_rand_freq         (){return m_dnacmd_eat_pollut_rand_freq;};
    static float dnacmd_change_dir_rand_freq         (){return m_dnacmd_change_dir_rand_freq;};
    static float dnacmd_goto_rand_freq               (){return m_dnacmd_goto_rand_freq;};
    static float dnacmd_give_rand_freq               (){return m_dnacmd_give_rand_freq;};
    static float dnacmd_devide_rand_freq             (){return m_dnacmd_devide_rand_freq;};
    static float dnacmd_create_armor_rand_freq       (){return m_dnacmd_create_armor_rand_freq;};
    static int   dnacmd_goto_max_depth               (){return m_dnacmd_goto_max_depth;};
    static int   dnacmd_random_value_max             (){return m_dnacmd_random_value_max;};
    
    static float dna_mut_insert_new_branch_rand_freq (){return m_dna_mut_insert_new_branch_rand_freq;};
    static float dna_mut_insert_codon_rand_freq      (){return m_dna_mut_insert_codon_rand_freq;};
    static float dna_mut_erase_codon_rand_freq       (){return m_dna_mut_erase_codon_rand_freq;};
    static float dna_mut_randomize_codon_rand_freq   (){return m_dna_mut_randomize_codon_rand_freq;};
    static float dna_mut_bind_codon_rand_freq        (){return m_dna_mut_bind_codon_rand_freq;};

    static float create_codon_data_rand_freq (){return m_create_codon_data_rand_freq;};
    static float create_codon_if_rand_freq   (){return m_create_codon_if_rand_freq;};

    static int cell_mutation_chance   (){return m_cell_mutation_chance;};
    static int cell_age_factor        (){return m_cell_age_factor;};
    static int cell_rotation_by_chance(){return m_cell_rotation_by_chance;};
    static int cell_max_energy        (){return m_cell_max_energy;};
    static int cell_max_minerals      (){return m_cell_max_minerals;};
    static int cell_max_armor         (){return m_cell_max_armor;};
    static int cell_pollut_coeff_die  (){return m_cell_pollut_coeff_die;};

    static int      cell_const_energy_dec         (){return m_cell_const_energy_dec;};
    static int      cell_mengen_min_minerals      (){return m_cell_mengen_min_minerals;};
    static int      cell_mengen_energy_inc        (){return m_cell_mengen_energy_inc;};
    static float    cell_mineral_armor_coef       (){return m_cell_mineral_armor_coef;};
    static float    cell_mineral_photo_bonus      (){return m_cell_mineral_photo_bonus;};
    static int      cell_attack_cost              (){return m_cell_attack_cost;};
    static float    cell_attack_efficiency        (){return m_cell_attack_efficiency;};
    static int      cell_attack_energy_inc        (){return m_cell_attack_energy_inc;};
    static float    cell_armor_effiicency_c1      (){return m_cell_armor_effiicency_c1;};
    static float    cell_armor_effiicency_c2      (){return m_cell_armor_effiicency_c2;};
    static int      cell_armor_cost               (){return m_cell_armor_cost;};
    static float    cell_armor_move_debuff        (){return m_cell_armor_move_debuff;};
    static float    cell_armor_photo_debuff       (){return m_cell_armor_photo_debuff;};
    static float    cell_organic_eat_efficiency   (){return m_cell_organic_eat_efficiency;};
    static int      cell_organic_energy_inc       (){return m_cell_organic_energy_inc;};
    static int      cell_organic_after_death_min  (){return m_cell_organic_after_death_min;};
    static int      cell_pollut_min_to_eat        (){return m_cell_pollut_min_to_eat;};
    static int      cell_pollut_energy_inc        (){return m_cell_pollut_energy_inc;};
    static float    cell_pollut_after_death       (){return m_cell_pollut_after_death;};
    static float    cell_devide_parent_frac       (){return m_cell_devide_parent_frac;};
    static int      cell_devide_auto_border       (){return m_cell_devide_auto_border;};
    static int      cell_devide_action_border     (){return m_cell_devide_action_border;};
    static int      cell_devide_cost              (){return m_cell_devide_cost;};

    static sf::Color    cell_color_when_appears   (){return m_cell_color_when_appears;};
    static sf::Color    cell_color_angry          (){return m_cell_color_angry;};
    static sf::Color    cell_color_phtss          (){return m_cell_color_phtss;};
    static sf::Color    cell_color_miner          (){return m_cell_color_miner;};
    static sf::Color    cell_color_pollut         (){return m_cell_color_pollut;};
    static float        cell_color_blend_factor   (){return m_cell_color_blend_factor;};
    static sf::Color    cell_display_color_empty  (){return sf::Color::Black;};
    static sf::Color    cell_display_color_energy (){return sf::Color::Yellow;};
    static sf::Color    cell_display_color_mineral(){return sf::Color::Blue;};
    static sf::Color    cell_display_color_armor  (){return sf::Color::Cyan;};
    static sf::Color    cell_display_color_age    (){return sf::Color::Magenta;};

    static sf::Color    field_color_sky           (){return m_field_color_sky;};
    static sf::Color    field_color_depth         (){return m_field_color_depth;};
    static sf::Color    field_color_organic       (){return m_field_color_organic;};
    static sf::Vector2i field_size                (){return m_field_size;};
    static int          field_num_of_segments     (){return m_field_num_of_segments;};
    static int          field_segment_size        (){return field_size().y / field_num_of_segments();};
    static int          field_light_level_max     (){return m_field_light_level_max;};
    static int          field_light_max_depth     (){return m_field_light_max_depth;};
    static int          field_minerals_level_max  (){return m_field_minerals_level_max;};
    static int          field_minerals_max_depth  (){return m_field_minerals_max_depth;};
    static int          field_pollution_max       (){return m_field_pollution_max;};
    static int          field_minerals_max        (){return m_field_minerals_max;};
    static const float* field_undercurrent_speed  (){return m_field_undercurrent_speed;};



    static void load_from(std::stringstream &in);

};



#endif // H_LS_GCONSTS