#ifndef H_LS_DNA
#define H_LS_DNA



#include <random>
#include <vector>
#include <set>
#include <map>
#include <sstream>

#include "gconsts.h"
#include "math.h"



struct DNACommand
{
    enum Type : char
    {
        Photosynthesis,
        Menerogenesis,
        Move,
        Attack,
        EatPollut,
        ChangeDir,
        Goto,
        GiveResource,
        Devide,
        CreateArmor,

        Warning_CaseIsEmpty,
        Error_Stackoverflow,
        Error_DnaEmpty
    };

    static int commands_count() {return 10;};
    static std::string to_str(Type type);
    std::string to_str() const {return to_str(type);};

    static DNACommand get_rand_cmd();


    Type type;
    int data;
};



class DNA;
class Cell;
class Field;
class CodonIf;

class ACodon
{

public:

    using CodonIdType = long long;

private:

    static std::set<CodonIdType> m_ids;
    CodonIdType m_id;


    std::vector<ACodon *> m_observers;
    virtual void unbind_object(const ACodon *object) {};

public:

    ACodon();
    virtual ~ACodon();

    CodonIdType get_id() const {return m_id;};
    void set_id(CodonIdType id) {m_id = id;};

    void bind_observer(ACodon *observer);
    void unbind_observer(ACodon *observer);
    int get_observers_count() {return m_observers.size();}
    static void delete_codon(ACodon *codon);

    virtual DNACommand get_command(const Field *context, const Cell *this_cell) = 0;

    virtual std::vector<ACodon *> get_all_child_codons() = 0;
    virtual std::vector<CodonIf *> get_all_incompl_child_codons_if() = 0;
    virtual std::vector<ACodon *> get_all_leaf_codons() = 0;

    virtual void randomize() = 0;

    virtual ACodon * copy(DNA *dna) = 0;
    virtual std::string save(std::set<CodonIdType> &except) = 0;
    virtual void load(std::stringstream &data) = 0;

    virtual std::string print() const = 0;

};



class CodonIf : public ACodon
{

public:

enum class TypeOfValue : char
{
    GetAge,
    GetLightLevel,
    GetEnergyLevel,
    GetNeighboursCount,
    GetPollutionLevel,
    GetMineralsLevel,
    IsThereCellInThisDir,

    ENUM_SIZE
};

enum class TypeOfRelation : char
{
    IsMoreThan,
    IsLessThan,

    ENUM_SIZE
};

static std::string type_to_str(TypeOfValue type);
static std::string type_to_str(TypeOfRelation type);
static int max_value(TypeOfValue value_type);



private:

    TypeOfValue     m_type_of_value;
    TypeOfRelation  m_type_of_relation;
    int             m_value;

    ACodon *m_truth_codon;
    ACodon *m_lie_codon;
    
    void unbind_object(const ACodon *object) override;

public:

    CodonIf(
        TypeOfValue     type_of_value,
        TypeOfRelation  type_of_relation,
        int             value,
        
        ACodon *truth_codon = nullptr,
        ACodon *lie_codon = nullptr
    );
    ~CodonIf();

    void set_truth_codon(ACodon *codon);
    void set_lie_codon(ACodon *codon);
    void emplace_codon_in_rand_place(ACodon *codon);
    
    std::vector<ACodon *> get_all_child_codons()             override;
    std::vector<CodonIf *> get_all_incompl_child_codons_if() override;
    std::vector<ACodon *> get_all_leaf_codons()              override;

    DNACommand get_command(const Field *context, const Cell *this_cell) override;

    void randomize() override;
    
    ACodon * copy(DNA *dna) override;
    std::string save(std::set<CodonIdType> &except) override;
    void load(std::stringstream &data) override;
    
    std::string print() const override;

};



class CodonData : public ACodon
{

private:

    DNACommand m_dna_command;

public:

    CodonData(DNACommand dna_command);

    std::vector<ACodon *> get_all_child_codons()             override;
    std::vector<CodonIf *> get_all_incompl_child_codons_if() override;
    std::vector<ACodon *> get_all_leaf_codons()              override;
    

    DNACommand get_command(const Field *context, const Cell *this_cell) override;
    void randomize() override;
    
    ACodon * copy(DNA *dna) override;
    std::string save(std::set<CodonIdType> &except) override;
    void load(std::stringstream &data) override;
    
    std::string print() const override;

};



class DNA
{

private:

    const int dna_size() const;
    
    std::vector<ACodon *> m_codons;
    
    int m_cur_cmd_num;

    ACodon * create_random_codon();
    void clear();

    void mutate_erase();

public:

    enum class CodonType : char
    {
        Data,
        If
    };

    DNA();
    ~DNA();

    void next_cmd();
    void goto_cmd(int num_of_cmd);
    DNACommand get_cmd(const Field *context, const Cell *this_cell);

    void mutate();
    void grow_old();

    std::string save() const;
    void load(std::stringstream &data);
    DNA * copy() const;

    std::string print() const;
};



#endif // H_LS_DNA