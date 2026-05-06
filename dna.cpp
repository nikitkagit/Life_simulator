#include "dna.h"
#include "cell.h"
#include "field.h"

#include <iostream>



// public:

    std::string DNACommand::to_str(Type type)
    {
        switch (type)
        {
        case Type::Photosynthesis:
            return "Photosynthesis";
            break;
        case Type::Menerogenesis:
            return "Menerogenesis";
            break;
        case Type::Move:
            return "Move";
            break;
        case Type::Attack:
            return "Attack";
            break;
        case Type::EatPollut:
            return "Eat pollut";
            break;
        case Type::ChangeDir:
            return "Change dir";
            break;
        case Type::Goto:
            return "Goto";
            break;
        case Type::GiveResource:
            return "Give resource";
            break;
        case Type::Devide:
            return "Devide";
            break;
        case Type::CreateArmor:
            return "Create armor";
            break;
        }
        return "data_codon_error";
    }

    DNACommand DNACommand::get_rand_cmd()
    {
        const float norm_factor
            = LSGConsts::dnacmd_photosynthesis_rand_freq()
            + LSGConsts::dnacmd_menerogenesis_rand_freq()
            + LSGConsts::dnacmd_move_rand_freq()
            + LSGConsts::dnacmd_attack_rand_freq()
            + LSGConsts::dnacmd_eat_pollut_rand_freq()
            + LSGConsts::dnacmd_change_dir_rand_freq()
            + LSGConsts::dnacmd_goto_rand_freq()
            + LSGConsts::dnacmd_give_rand_freq()
            + LSGConsts::dnacmd_devide_rand_freq()
            + LSGConsts::dnacmd_create_armor_rand_freq();
        float random_float = rand() / float(RAND_MAX) * norm_factor;

        DNACommand res;

        random_float -= LSGConsts::dnacmd_photosynthesis_rand_freq();
        if (random_float < 0.f)
        {
            res.type = Type::Photosynthesis;
            goto leave_case;
        }
        random_float -= LSGConsts::dnacmd_menerogenesis_rand_freq();
        if (random_float < 0.f)
        {
            res.type = Type::Menerogenesis;
            goto leave_case;
        }
        random_float -= LSGConsts::dnacmd_move_rand_freq();
        if (random_float < 0.f)
        {
            res.type = Type::Move;
            goto leave_case;
        }
        random_float -= LSGConsts::dnacmd_attack_rand_freq();
        if (random_float < 0.f)
        {
            res.type = Type::Attack;
            goto leave_case;
        }
        random_float -= LSGConsts::dnacmd_eat_pollut_rand_freq();
        if (random_float < 0.f)
        {
            res.type = Type::EatPollut;
            goto leave_case;
        }
        random_float -= LSGConsts::dnacmd_change_dir_rand_freq();
        if (random_float < 0.f)
        {
            res.type = Type::Goto;
            goto leave_case;
        }
        random_float -= LSGConsts::dnacmd_goto_rand_freq();
        if (random_float < 0.f)
        {
            res.type = Type::ChangeDir;
            goto leave_case;
        }
        random_float -= LSGConsts::dnacmd_give_rand_freq();
        if (random_float < 0.f)
        {
            res.type = Type::GiveResource;
            goto leave_case;
        }
        random_float -= LSGConsts::dnacmd_devide_rand_freq();
        if (random_float < 0.f)
        {
            res.type = Type::Devide;
            goto leave_case;
        }
        random_float -= LSGConsts::dnacmd_create_armor_rand_freq();
        // if (random_float < 0.f) else
        {
            res.type = Type::CreateArmor;
            goto leave_case;
        }
        leave_case:

        res.data = rand() * rand();
        return res;
    }

// private:

    std::set<ACodon::CodonIdType> ACodon::m_ids = std::set<ACodon::CodonIdType>();

// public:

    
    ACodon::ACodon()
        : m_id(rand() * rand())
    {
        auto id_i = m_ids.find(m_id);
        while (id_i != m_ids.end())
        {
            m_id = rand() * rand();
            id_i = m_ids.find(m_id);
        }
        m_ids.insert(m_id);
    }

    ACodon::~ACodon()
    {
        m_ids.erase(m_id);
    }
    
    void ACodon::bind_observer(ACodon *observer)
    {
        m_observers.push_back(observer);
    }

    void ACodon::unbind_observer(ACodon *observer)
    {
        auto i = std::find(m_observers.begin(), m_observers.end(), observer);
        if (i != m_observers.end())
            m_observers.erase(i);
    }

    void ACodon::delete_codon(ACodon *codon)
    {
        for (ACodon *obs : codon->m_observers)
            obs->unbind_object(codon);
        delete codon;
    }

// private:

    std::string CodonIf::type_to_str(TypeOfValue type)
    {
        switch (type)
        {
        case TypeOfValue::GetAge:
            return "Age";
            break;
        case TypeOfValue::GetLightLevel:
            return "Light level";
            break;
        case TypeOfValue::GetEnergyLevel:
            return "Energy level";
            break;
        case TypeOfValue::GetNeighboursCount:
            return "Neighbours count";
            break;
        case TypeOfValue::GetPollutionLevel:
            return "Pollution level";
            break;
        case TypeOfValue::GetMineralsLevel:
            return "Minerals level";
            break;
        case TypeOfValue::IsThereCellInThisDir:
            return "Is there cell in dir";
            break;
        }
        return "CodonIf_TypeOfValue_error";
    }

    std::string CodonIf::type_to_str(TypeOfRelation type)
    {
        switch (type)
        {
        case TypeOfRelation::IsLessThan:
            return "Is less than";
            break;
        case TypeOfRelation::IsMoreThan:
            return "Is more than";
            break;
        }
        return "CodonIf_TypeOfRelation_error";
    }
    
    int CodonIf::max_value(TypeOfValue value_type)
    {
        switch (value_type)
        {
        case TypeOfValue::GetAge:
            return INT_MAX - 1;
            break;
        case TypeOfValue::GetLightLevel:
            return LSGConsts::field_light_level_max();
            break;
        case TypeOfValue::GetEnergyLevel:
            return LSGConsts::cell_max_energy();
            break;
        case TypeOfValue::GetNeighboursCount:
            return 8;
            break;
        case TypeOfValue::GetPollutionLevel:
            return LSGConsts::field_pollution_max();
            break;
        case TypeOfValue::GetMineralsLevel:
            return LSGConsts::cell_max_minerals();
            break;
        case TypeOfValue::IsThereCellInThisDir:
            return 7;
            break;
        }
        return -1;
    }
    
    void CodonIf::unbind_object(const ACodon *object)
    {
        if (m_truth_codon == object && object != nullptr)
        {
            m_truth_codon = nullptr;
        }
        else if (m_lie_codon == object && object != nullptr)
        {
            m_lie_codon = nullptr;
        }
    }

// public:

    CodonIf::CodonIf(
        TypeOfValue     type_of_value,
        TypeOfRelation  type_of_relation,
        int             value,
        
        ACodon *truth_codon,
        ACodon *lie_codon
    ) :
        m_type_of_value(type_of_value),
        m_type_of_relation(type_of_relation),
        m_value(value)
    {
        m_truth_codon = nullptr;
        m_lie_codon = nullptr;

        set_truth_codon(truth_codon);
        set_lie_codon(lie_codon);
    }

    CodonIf::~CodonIf()
    {
        this->set_truth_codon(nullptr);
        this->set_lie_codon(nullptr);
    }
    
    void CodonIf::set_truth_codon(ACodon *codon)
    {
        if (m_truth_codon != nullptr)
        {
            m_truth_codon->unbind_observer(this);
            if (m_truth_codon->get_observers_count() == 0)
                delete m_truth_codon;
        }
        m_truth_codon = codon;
        if (m_truth_codon != nullptr)
            m_truth_codon->bind_observer(this);
    }

    void CodonIf::set_lie_codon(ACodon *codon)
    {
        if (m_lie_codon != nullptr)
        {
            m_lie_codon->unbind_observer(this);
            if (m_lie_codon->get_observers_count() == 0)
                delete m_lie_codon;
        }
        m_lie_codon = codon;
        if (m_lie_codon != nullptr)
            m_lie_codon->bind_observer(this);
    }
    
    void CodonIf::emplace_codon_in_rand_place(ACodon *codon)
    {
        if (m_truth_codon == nullptr && m_lie_codon == nullptr)
        {
            if (rand() % 2)
                set_truth_codon(codon);
            else
                set_lie_codon(codon);
        }
        else if (m_truth_codon == nullptr)
        {
            set_truth_codon(codon);
        }
        else if (m_lie_codon == nullptr)
        {
            set_lie_codon(codon);
        }
    }
    
    std::vector<ACodon *> CodonIf::get_all_child_codons()
    {
        std::vector<ACodon *> truth_vector;
        std::vector<ACodon *> lie_vector;
        if (m_truth_codon != nullptr)
            truth_vector = m_truth_codon->get_all_child_codons();
        if (m_lie_codon != nullptr)
            lie_vector = m_lie_codon->get_all_child_codons();
        
        std::vector<ACodon *> result = truth_vector;
        result.insert(result.end(), lie_vector.begin(), lie_vector.end());
        result.push_back(this);
        return result;
    }

    std::vector<CodonIf *> CodonIf::get_all_incompl_child_codons_if()
    {
        std::vector<CodonIf *> truth_vector;
        std::vector<CodonIf *> lie_vector;
        if (m_truth_codon != nullptr)
            truth_vector = m_truth_codon->get_all_incompl_child_codons_if();
        if (m_lie_codon != nullptr)
            lie_vector = m_lie_codon->get_all_incompl_child_codons_if();
        
        std::vector<CodonIf *> result = truth_vector;
        result.insert(result.end(), lie_vector.begin(), lie_vector.end());
        if (m_truth_codon == nullptr || m_lie_codon == nullptr)
        {
            result.push_back(this);
        }
        return result;
    }

    std::vector<ACodon *> CodonIf::get_all_leaf_codons()
    {
        std::vector<ACodon *> truth_vector;
        std::vector<ACodon *> lie_vector;
        if (m_truth_codon != nullptr)
            truth_vector = m_truth_codon->get_all_leaf_codons();
        if (m_lie_codon != nullptr)
            lie_vector = m_lie_codon->get_all_leaf_codons();
        
        std::vector<ACodon *> result = truth_vector;
        result.insert(result.end(), lie_vector.begin(), lie_vector.end());
        if (m_truth_codon == nullptr && m_lie_codon == nullptr)
        {
            result.push_back(this);
        }
        return result;
    }

    DNACommand CodonIf::get_command(const Field *context, const Cell *this_cell)
    {
        const bool relation_is_less = m_type_of_relation == TypeOfRelation::IsLessThan;
        const int value = m_value % (max_value(m_type_of_value) + 1);
        bool is_more = false;
        bool is_equals = false;
        switch (m_type_of_value)
        {
        case TypeOfValue::GetAge:
            is_more = this_cell->get_age() > value;
            is_equals = this_cell->get_age() == value;
            break;
        case TypeOfValue::GetLightLevel:
            is_more = context->get_light_level(this_cell->get_position()) > value;
            is_equals = context->get_light_level(this_cell->get_position()) == value;
            break;
        case TypeOfValue::GetEnergyLevel:
            is_more = this_cell->get_energy() > value;
            is_equals = this_cell->get_energy() == value;
            break;
        case TypeOfValue::GetMineralsLevel:
            is_more = context->get_minerals_level(this_cell->get_position()) > value;
            is_equals = context->get_minerals_level(this_cell->get_position()) == value;
            break;
        case TypeOfValue::GetNeighboursCount:
        {
            int neighbours_count = 0;
            context->prepare_all_neighbours(this_cell, [&neighbours_count](const Cell *neighbour){
                if (neighbour != nullptr)
                    neighbours_count++;
            });
            break;
        }
        case TypeOfValue::GetPollutionLevel:
            is_more = context->get_pollution_level(this_cell->get_position()) > value;
            is_equals = context->get_pollution_level(this_cell->get_position()) == value;
            break;
        case TypeOfValue::IsThereCellInThisDir:
        {
            int neighbour_number = 0;
            context->prepare_all_neighbours(
                this_cell,
                [&neighbour_number, &is_equals, value](const Cell *neighbour)
                {
                    is_equals |= neighbour != nullptr && neighbour_number == value % 8;
                    neighbour_number++;
                }
            );
            is_equals ^= relation_is_less;
            break;
        }
        };

        if ((is_more xor relation_is_less) || is_equals)
        {
            if (m_truth_codon != nullptr)
                return m_truth_codon->get_command(context, this_cell);
        }
        else
        {
            if (m_lie_codon != nullptr)
                return m_lie_codon->get_command(context, this_cell);
        }

        DNACommand cmd;
        cmd.type = DNACommand::Warning_CaseIsEmpty;
        return cmd;
    }

    void CodonIf::randomize()
    {
        m_type_of_value = CodonIf::TypeOfValue(
            rand() % int(CodonIf::TypeOfValue::ENUM_SIZE)
        );
        m_type_of_relation = CodonIf::TypeOfRelation(
            rand() % int(CodonIf::TypeOfRelation::ENUM_SIZE)
        );
        m_value = rand() % LSGConsts::dnacmd_random_value_max();
    }
    
    ACodon * CodonIf::copy(DNA *dna)
    {
        ACodon *truth_codon_copy = nullptr;
        ACodon *lie_codon_copy = nullptr;
        if (m_truth_codon != nullptr)
            truth_codon_copy = m_truth_codon->copy(dna);
        if (m_lie_codon != nullptr)
            lie_codon_copy = m_lie_codon->copy(dna);
        return new CodonIf(
            m_type_of_value, m_type_of_relation, m_value,
            truth_codon_copy, lie_codon_copy
            );
    }
    
    std::string CodonIf::save(std::set<CodonIdType> &except)
    {
        if (except.find(get_id()) == except.end())
        {
            except.insert(get_id());

            std::stringstream data;
            data << int(DNA::CodonType::If) << " "
                << this->get_id() << " "
                << int(m_type_of_value) << " "
                << int(m_type_of_relation) << " "
                << m_value << " ";
            if (m_truth_codon != nullptr)
                data << m_truth_codon->get_id();
            else
                data << -1;
            data << " ";
            if (m_lie_codon != nullptr)
                data << m_lie_codon->get_id();
            else
                data << -1;
            data << " ";

            if (m_truth_codon != nullptr)
                data << m_truth_codon->save(except);
            if (m_lie_codon != nullptr)
                data << m_lie_codon->save(except);
                
            return data.str();
        }
        else
        {
            return std::string();
        }
    }
    
    void CodonIf::load(std::stringstream &loading_data)
    {
        std::string buffer;
        loading_data >> buffer;
        m_type_of_value = TypeOfValue(std::stoi(buffer));
        loading_data >> buffer;
        m_type_of_relation = TypeOfRelation(std::stoi(buffer));
        loading_data >> buffer;
        m_value = std::stoi(buffer);
    }
    
    std::string CodonIf::print() const
    {
        std::stringstream data;
        data << "CodonIf: ";
        data << this;
        data << " (" << get_id() << ")";
        data << '\n';
        
        data << "|| ";
        data << type_to_str(m_type_of_value);
        data << " - ";
        data << type_to_str(m_type_of_relation);
        data << " - ";
        data << m_value % (max_value(m_type_of_value) + 1);
        data << " ||\n";

        data << "|| ";
        data << m_truth_codon;
        data << " - ";
        data << m_lie_codon;
        data << " ||\n";

        data << "|>-------------------<|\n";
        if (m_truth_codon != nullptr)
            data << m_truth_codon->print();
        else
            data << "nullptr";
        data << "\n-===-------------------===-\n";
        if (m_lie_codon != nullptr)
            data << m_lie_codon->print();
        else
            data << "nullptr";
        data << "\n|>-------------------<|\n";

        return data.str();
    }

// public:

    CodonData::CodonData(DNACommand dna_command) :
        m_dna_command(dna_command)
    {

    }

    std::vector<ACodon *> CodonData::get_all_child_codons()
    {
        return get_all_leaf_codons();
    }

    std::vector<CodonIf *> CodonData::get_all_incompl_child_codons_if()
    {
        std::vector<CodonIf *> empty_vector;
        return empty_vector;
    }

    std::vector<ACodon *> CodonData::get_all_leaf_codons()
    {
        std::vector<ACodon *> data;
        data.push_back(this);
        return data;
    }
    
    DNACommand CodonData::get_command(const Field *context, const Cell *this_cell)
    {
        return m_dna_command;
    };
    
    void CodonData::randomize()
    {
        m_dna_command = DNACommand::get_rand_cmd();
    }
    
    ACodon * CodonData::copy(DNA *dna)
    {
        return new CodonData(m_dna_command);
    }
    
    std::string CodonData::save(std::set<CodonIdType> &except)
    {
        if (except.find(get_id()) == except.end())
        {
            except.insert(get_id());

            std::stringstream data;
            data << int(DNA::CodonType::Data) << " "
                << this->get_id() << " "
                << int(m_dna_command.type) << " "
                << m_dna_command.data << " ";

            return data.str();
        }
        else
        {
            return std::string();
        }
    }

    void CodonData::load(std::stringstream &loading_data)
    {
        std::string buffer;
        loading_data >> buffer;
        m_dna_command.type = DNACommand::Type(std::stoi(buffer));
        loading_data >> buffer;
        m_dna_command.data = std::stoi(buffer);
    }
    
    std::string CodonData::print() const
    {
        std::stringstream data;
        data << "CodonData: " << this << " (" << get_id() << ")" << '\n';
        data << "|| " << m_dna_command.to_str() << " ||\n";
        data << "|| " << m_dna_command.data << " ||\n";
        
        return data.str();
    }



// private:

    const int DNA::dna_size() const {return m_codons.size();}

    ACodon * DNA::create_random_codon()
    {
        const float norm_factor
            = LSGConsts::create_codon_data_rand_freq()
            + LSGConsts::create_codon_if_rand_freq();
            
        float random_float = rand() / float(RAND_MAX) * norm_factor;
        ACodon *new_codon = nullptr;

        random_float -= LSGConsts::create_codon_data_rand_freq();
        if (random_float <= 0.f)
        {
            new_codon = new CodonData(DNACommand());
            goto leave_case;
        }
        random_float -= LSGConsts::create_codon_if_rand_freq();
        // if (random_float <= 0.f) else
        {
            new_codon = new CodonIf(
                CodonIf::TypeOfValue(0),
                CodonIf::TypeOfRelation(0),
                0, nullptr, nullptr
                );
            goto leave_case;
        }
        leave_case:

        new_codon->randomize();

        return new_codon;
    }
    
    void DNA::clear()
    {
        for (ACodon *codon : m_codons)
        {
            delete codon;
        }
        m_codons.clear();
    }

    void DNA::mutate_erase()
    {
        ACodon *rand_node = *(m_codons.begin() + (rand() % dna_size()));
        std::vector<ACodon *> leaf_codons
            = rand_node->get_all_leaf_codons();
        
        ACodon *leaf = *(leaf_codons.begin() + (rand() % leaf_codons.size()));
        if (leaf == rand_node)
        {
            m_codons.erase(std::find(m_codons.begin(), m_codons.end(), leaf));
        }
        ACodon::delete_codon(leaf);
    }



    DNA::DNA() :
        m_cur_cmd_num(0),
        m_codons()
    {
        DNACommand cmd1;
        cmd1.type = DNACommand::Photosynthesis;
        ACodon *photosyntesis = new CodonData(cmd1);
        m_codons.push_back(photosyntesis);
    }
    
    DNA::~DNA()
    {
        clear();
    }
    
    void DNA::next_cmd()
    {
        goto_cmd(m_cur_cmd_num + 1);
    }
    
    void DNA::goto_cmd(int num_of_cmd)
    {
        if (dna_size() > 0)
            m_cur_cmd_num = num_of_cmd % dna_size();
    }
    
    DNACommand DNA::get_cmd(const Field *context, const Cell *this_cell)
    {
        DNACommand cmd;
        if (m_codons.empty())
            cmd.type = DNACommand::Error_DnaEmpty;
        else
        {
            const int max_i = LSGConsts::dnacmd_goto_max_depth();
            cmd = m_codons[m_cur_cmd_num % m_codons.size()]->get_command(context, this_cell);
            for (int i = 0; i < max_i && cmd.type == DNACommand::Goto; ++i)
            {
                goto_cmd(cmd.data);
                cmd = m_codons[m_cur_cmd_num % m_codons.size()]->get_command(context, this_cell);
            }
            if (cmd.type == DNACommand::Goto)
                cmd.type = DNACommand::Error_Stackoverflow;
        }
        
        return cmd;
    }
    
    void DNA::mutate()
    {
        const float norm_factor
            = LSGConsts::dna_mut_insert_new_branch_rand_freq()
            + LSGConsts::dna_mut_insert_codon_rand_freq()
            + LSGConsts::dna_mut_erase_codon_rand_freq()
            + LSGConsts::dna_mut_randomize_codon_rand_freq()
            + LSGConsts::dna_mut_bind_codon_rand_freq();
        float random_float = rand() / float(RAND_MAX) * norm_factor;
        
        random_float -= LSGConsts::dna_mut_insert_new_branch_rand_freq();
        if (m_codons.empty() || random_float < 0.f)
        {
            auto insert_pos_i = m_codons.begin() + (rand() % (dna_size() + 1));
            m_codons.insert(insert_pos_i, DNA::create_random_codon());
            goto leave_case;
        }
        else
        {
            ACodon *rand_node = *(m_codons.begin() + (rand() % dna_size()));

            random_float -= LSGConsts::dna_mut_insert_codon_rand_freq();
            if (random_float < 0.f)
            {
                std::vector<CodonIf *> vacant_places
                    = rand_node->get_all_incompl_child_codons_if();
                
                if (!vacant_places.empty())
                {
                    CodonIf *vacant_codon = *(vacant_places.begin() + (rand() % vacant_places.size()));
                    vacant_codon->emplace_codon_in_rand_place(this->create_random_codon());
                }
                goto leave_case;
            }
            random_float -= LSGConsts::dna_mut_erase_codon_rand_freq();
            if (random_float < 0.f)
            {
                mutate_erase();
                goto leave_case;
            }
            random_float -= LSGConsts::dna_mut_randomize_codon_rand_freq();
            if (random_float < 0.f)
            {
                std::vector<ACodon *> codons
                    = rand_node->get_all_child_codons();
                
                ACodon *rand_codon = *(codons.begin() + (rand() % codons.size()));
                rand_codon->randomize();
                goto leave_case;
            }
            random_float -= LSGConsts::dna_mut_bind_codon_rand_freq();
            // if (random_float < 0.f) else
            {
                std::vector<CodonIf *> vacant_places
                    = rand_node->get_all_incompl_child_codons_if();
                
                if (!vacant_places.empty())
                {
                    CodonIf *vacant_codon = *(vacant_places.begin() + (rand() % vacant_places.size()));
                    std::vector<ACodon *> codons = vacant_codon->get_all_child_codons();
                    codons.erase(std::find(codons.begin(), codons.end(), vacant_codon));
                    if (!codons.empty())
                    {
                        ACodon *target = *(codons.begin() + (rand() % codons.size()));
                        vacant_codon->emplace_codon_in_rand_place(target);
                    }
                }
            }
        }
        leave_case:;
    }
    
    void DNA::grow_old()
    {
        mutate_erase();
    }
    
    std::string DNA::save() const
    {
        std::stringstream data;
        data << m_cur_cmd_num << " ";
        std::set<ACodon::CodonIdType> loaded_codon_ids;
        for (auto codon : m_codons)
            data << "node " << codon->save(loaded_codon_ids);
        data << "end" << " ";
        return data.str();
    }

    void DNA::load(std::stringstream &data)
    {
        this->clear();

        std::map<ACodon::CodonIdType, ACodon *> loaded_codons;
        struct CodonIfWithIds
        {
            CodonIf *codon;
            ACodon::CodonIdType truth_codon_id;
            ACodon::CodonIdType lie_codon_id;
        };
        std::vector<CodonIfWithIds> codons_which_req_bind;

        std::string buff;
        data >> buff;
        m_cur_cmd_num = std::stoi(buff);

        while (true)
        {
            bool is_node = false;
            data >> buff;
            if (buff == "node")
            {
                data >> buff;
                is_node = true;
            }
            else if (buff == "end")
            {
                break;
            }
            CodonType codon_type = CodonType(std::stoi(buff));
            data >> buff;
            ACodon::CodonIdType codon_id = ACodon::CodonIdType(std::stoll(buff));

            ACodon *loaded;

            switch (codon_type)
            {
            case CodonType::Data:
                loaded = new CodonData({DNACommand::Type(0), 0});
                loaded->load(data);
                break;
            case CodonType::If:
            {
                CodonIf *loaded_if_codon = new CodonIf(
                    CodonIf::TypeOfValue(0), CodonIf::TypeOfRelation(0), 0,
                    nullptr, nullptr
                    );
                loaded = loaded_if_codon;
                loaded->load(data);

                data >> buff;
                ACodon::CodonIdType truth_codon_id = std::stoll(buff);
                data >> buff;
                ACodon::CodonIdType lie_codon_id = std::stoll(buff);
                codons_which_req_bind.push_back({loaded_if_codon, truth_codon_id, lie_codon_id});
                break;
            }
            }

            loaded->set_id(codon_id);

            loaded_codons.insert({codon_id, loaded});
            if (is_node)
                m_codons.push_back(loaded);
        }

        for (auto cwis : codons_which_req_bind)
        {
            ACodon *truth_codon = nullptr;
            ACodon *lie_codon = nullptr;

            if (cwis.truth_codon_id != -1)
                truth_codon = (*loaded_codons.find(cwis.truth_codon_id)).second;
            if (cwis.lie_codon_id != -1)
                lie_codon = (*loaded_codons.find(cwis.lie_codon_id)).second;
            cwis.codon->set_truth_codon(truth_codon);
            cwis.codon->set_lie_codon(lie_codon);
        }
    }

    DNA * DNA::copy() const
    {
        DNA *copied = new DNA();
        copied->m_cur_cmd_num = this->m_cur_cmd_num;
        copied->clear();
        for (ACodon *codon : this->m_codons)
        {
            copied->m_codons.push_back(codon->copy(copied));
        }
        return copied;
    }
    
    std::string DNA::print() const
    {
        std::stringstream data;
        data << "____________________________________________________________________________\n";
        data << "DNA size: " << m_codons.size() << '\n';
        data << "Current codon: " << m_cur_cmd_num << '\n';
        for (auto codon : m_codons)
        {
            data << codon->print();
            data << "____________________________________________________________________________\n";
        }
        return data.str();
    }