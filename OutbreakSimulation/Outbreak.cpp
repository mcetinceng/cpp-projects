#include "Outbreak.h"
#include <fstream>
#include <sstream>

Outbreak::Outbreak() : residence('R'), work('W'), school('S'), day(0) {}

Outbreak::~Outbreak()
{
    for (int i = 0; i < people.size(); i++)
    {
        delete people[i];
    }
    
}


std::vector<std::string> Outbreak::parseInputLine(const std::string &line)
{
    std::vector<std::string> tokens;
    std::stringstream stream(line);
    std::string token;
    while (stream >> token)
        tokens.push_back(token);
    return tokens;
}

std::string stripComment(const std::string &line)
{
    size_t position = line.find('#');
    return position == std::string::npos ? line : line.substr(0, position);
}

std::string joinNames(const std::vector<Person *> &people)
{
    std::string text;
    for (size_t i = 0; i < people.size(); i++)
        text += (i ? " " : "") + people[i]->name;
    return text;
}

std::string joinGroups(const std::vector<GroupNode *> &groups)
{
    std::string text;
    for (size_t i = 0; i < groups.size(); i++)
        text += (i ? " " : "") + groups[i]->groupId;
    return text;
}


void Outbreak::changeState(Person *person, Status status, bool isolated, int quarantineCount)
{
    if (person == nullptr)
    {
        return;
    }
    

    //if a person is infected then they have a contribution to "inf" (maybe to "quarInf" or "freeInf")
    //deleting that contribution to show how it changed after changing the state.
    if (person->status == INFECTED)
    {
        for (int t = 0; t < NUM_TREES; t++)
        {
            if (person->leaf[t] == nullptr) continue;
            GroupNode *group = person->leaf[t]->parent;
            GroupNode* cur = group;
            while (cur != nullptr)
            {
                cur -> inf--;
                if (person -> isFree())
                {
                    cur -> freeInf--;
                }
                cur = cur -> parent;
                
            }
            if (t == 0 && person -> isAtHome())
                group -> quarInf--;
        }
    }

    person -> status = status;
    person -> isolated = isolated;
    person -> quarantineCount = quarantineCount;

    //if they are infected "again" then nothing changes -1+1, if they are infected "now" counts will be increased +1
    if (person->status == INFECTED)
    {
        for (int t = 0; t < NUM_TREES; t++)
        {
            if (person->leaf[t] == nullptr) continue;
            GroupNode *group = person->leaf[t]->parent;
            GroupNode* cur = group;
            while (cur != nullptr)
            {
                cur -> inf++;
                if (person -> isFree())
                {
                    cur -> freeInf++;
                }
                cur = cur -> parent;
                
            }
            if (t == 0 && person -> isAtHome())
                group -> quarInf++;
        }
    }
    
}

void Outbreak::quarantineGroup(GroupNode *group, bool manual)
{
    if (group == nullptr)
    {
        return;
    }
    
    if (!group -> quarantined)
    {
        group -> quarantined = true;
        group -> zeroStreak = 0;
        std::vector<Person* > members = getTree(group -> tree).members(group);
        for (int i = 0; i < members.size(); i++)
        {
            Person* member = members[i];
            changeState(member, member -> status, member -> isolated, member -> quarantineCount + 1);
        }
    }
    if (manual)
    {
        group -> manual = true;
    }
    
    

}

void Outbreak::liftQuarantine(GroupNode *group)
{
    if (group == nullptr)
    {
        return;
    }
    

    if (group -> quarantined)
    {
        group -> quarantined = false;
        std::vector<Person* > members = getTree(group -> tree).members(group);
        for (int i = 0; i < members.size(); i++)
        {
            Person* member = members[i];
            changeState(member, member -> status, member -> isolated, member -> quarantineCount - 1);
        }
        group -> manual = false;
        group -> zeroStreak = 0;
    }
    
}

// ------------------------------------------------------------------ commands

bool Outbreak::infect(Person *person)
{
    if (person == nullptr)
    {
        return false;
    }
    
    if (person -> status == SUSCEPTIBLE)
    {
        changeState(person, INFECTED, person -> isolated, person -> quarantineCount);
        person -> infectionDay = day;
        return true;
    }
    
    return false;
}

bool Outbreak::isolate(Person *person)
{
    if (person == nullptr)
    {
        return false;
    }
    if (person -> status != RECOVERED && !person -> isolated)
    {
        changeState(person, person -> status, true, person -> quarantineCount);
        return true;
    }
    

    return false;
}

bool Outbreak::release(Person *person)
{
    if (person == nullptr)
    {
        return false;
    }
    if (person -> isolated)
    {
        changeState(person, person -> status, false, person -> quarantineCount);
        return true;
    }
    
    
    return false;
}

std::vector<Person *> Outbreak::isolateTop(int k)
{
    std::vector<Person *> isolated;
    std::vector<const TriageNode *> nodes = triage.top(k);
    for (int i = 0; i < nodes.size(); i++)
    {
        Person* person = getPerson(nodes[i] -> personId);
        if (isolate(person))
        {
            isolated.push_back(person);
        }
    }
    
    return isolated;
}

MoveResult Outbreak::movePerson(Person *person, GroupNode *group)
{
    MoveResult result;
    result.outcome = MoveResult::MOVED;
    result.blockingGroup = nullptr;
    if (person == nullptr || group == nullptr) return result;

    int treIdx = treeIndex(group -> tree);
    ContactTree &tree = getTree(treIdx);
    if (person -> leaf[treIdx] != nullptr)
    {
        GroupNode *cur = person -> leaf[treIdx] -> parent;
        result.blockingGroup = tree.nearestQuarantined(cur);
        if (result.blockingGroup != nullptr)
        {
            result.outcome = MoveResult::CANNOT_LEAVE;
            return result;
        }
    }

    result.blockingGroup = tree.nearestQuarantined(group);
    if (result.blockingGroup != nullptr)
    {
        result.outcome = MoveResult::CANNOT_ENTER;
        return result;
    }

    if (person -> leaf[treIdx] != nullptr)
        tree.detachPerson(person);
    tree.attachPerson(person, group);
    return result;
}


int Outbreak::exposure(int personId, int treeIdx) const
{
    if (personId < 0 || personId >= people.size())
    {
        return 0;
    }
    const Person* person = people[personId];
    switch (treeIdx)
    {
    case 0:
        return residence.exposure(person);
    case 1:
        return work.exposure(person);
    case 2:
        return school.exposure(person);
    }
    
    return 0;
}

int Outbreak::risk(int personId) const
{
    if (personId < 0 || personId >= people.size())
    {
        return 0;
    }
    return exposure(personId, 0) + exposure(personId, 1) + exposure(personId, 2);

}

long Outbreak::totalRisk() const
{
    int allRisk = 0;
    for (int i = 0; i < people.size(); i++)
    {
        if (people[i] -> isEligible())
        {
            allRisk += risk(people[i] -> id);
        }
    }
    
    return allRisk;
}


void Outbreak::refreshTriage()
{
    for (int i = 0; i < people.size(); i++){
        Person *p = people[i];
        int key;
        if (p -> isEligible()) 
        {
            key = risk(p -> id);
        } 
        else 
        {
            key = 0;
        }
        bool shouldBeIn = p -> isEligible() && (key > 0);
        
        if (p -> inTriage && (!shouldBeIn || p -> triageKey != key))
        {
            triage.remove(p -> triageKey, p -> id);
            p -> inTriage = false;
        }
        if (shouldBeIn && !p -> inTriage)
        {
            triage.insert(key, p -> id, p -> name);
            p -> inTriage = true;
            p -> triageKey = key;
        }
    }
}

std::vector<GroupNode *> Outbreak::autoQuarantinePass()
{
    std::vector<GroupNode *> quarantined;
    for (int i = 0; i < NUM_TREES; i++)
    {
        ContactTree &tree = getTree(i);
    
        std::vector<GroupNode *> groups = tree.postorderGroups();
        
        for (int j = 0; j < groups.size(); j++)
        {
            bool isQuarantined = false;
            if (groups[j] -> depth == 0 || groups[j] -> quarantined)
            {
                continue;
            }

            if (groups[j] -> depth == tree.leafDepth())
            {
                isQuarantined = (groups[j] -> count / 2) < groups[j] -> inf;
            }
            else{
                isQuarantined = tree.isCascade(groups[j]);
            }   
            if (isQuarantined)
            {
                quarantineGroup(groups[j], false);
                quarantined.push_back(groups[j]);
            }
            
        }

    }
    
    return quarantined;
}

std::vector<GroupNode *> Outbreak::liftPass()
{
    std::vector<GroupNode *> lifted;
    for (int i = 0; i < NUM_TREES; i++)
    {
        ContactTree &tree = getTree(i);
        std::vector<GroupNode *> nodes = tree.preorder();

        for (int j = 0; j < nodes.size(); j++)
        {
            if (nodes[j] -> isPerson() || !(nodes[j] -> quarantined) || nodes[j] -> manual)
            {
                continue;
            }
            if (nodes[j] -> inf == 0 && !tree.isCascade(nodes[j]))
            {
                nodes[j] -> zeroStreak++;
            }
            else{
                nodes[j] -> zeroStreak = 0;
            }
            
            if (nodes[j] -> zeroStreak >= params.liftDays)
            {
                liftQuarantine(nodes[j]);
                lifted.push_back(nodes[j]);
            }
        }
        
    }
    
    return lifted;
}

void Outbreak::advanceDay(std::ostream &log)
{
    day++;
    std::vector<Person *> recoveries;
    for (int i = 0; i < people.size(); i++)
    {
        if (people[i] -> status == INFECTED && (day - people[i] -> infectionDay >= params.recoveryDays))
        {
            changeState(people[i], RECOVERED, people[i] -> isolated, people[i] -> quarantineCount);
            recoveries.push_back(people[i]);
        }
        
    }

    std::vector<Person *> newInfects;
    
    for (int j = 0; j < people.size(); j++)
    {
        if (people[j] -> isEligible() && risk(people[j] -> id) >= params.infectThreshold)
        {
            newInfects.push_back(people[j]);
        }
    }

    for (int k = 0; k < newInfects.size(); k++)
    {
        infect(newInfects[k]);
    }
    

    std::vector<GroupNode *> quarantined = autoQuarantinePass();
    std::vector<GroupNode *> lifted = liftPass();

    refreshTriage();
    log << "Day " << day << ": recovered [" << joinNames(recoveries) << "] infected [" << joinNames(newInfects) << "] quarantined ["<< joinGroups(quarantined) << "] lifted [" << joinGroups(lifted) << "]" << std::endl;
}

int Outbreak::impact(GroupNode *group)
{

    if (group == nullptr || group -> quarantined)
    {
        return 0;
    }
    

    int before = totalRisk();
    quarantineGroup(group, false);
    int after = totalRisk();

    liftQuarantine(group);

    return before - after;
}

void Outbreak::runCommand(const std::string &line, std::ostream &log)
{
    std::vector<std::string> tokens = parseInputLine(line);
    if (tokens.empty() || tokens[0][0] == '#')
        return;

    
    if (tokens[0] == "INFECT")
    {
        Person* person = getPerson(std::stoi(tokens[2]));
        if (infect(person))
        {
            log << person -> name << " infected on day " << day << "." << std::endl;
        }
        else{
            log << person -> name << " ignored (" << statusToString(person -> status) << ")." << std::endl;
        }
        refreshTriage();
    }
    else if (tokens[0] == "ISOLATE")
    {
        Person* person = getPerson(std::stoi(tokens[2]));
        if (isolate(person))
        {
            log << person -> name << " isolated." << std::endl;
        }
        else{
            log << person -> name << " ignored." << std::endl;
        }
        refreshTriage();
    }
    else if (tokens[0] == "RELEASE")
    {
        Person* person = getPerson(std::stoi(tokens[2]));
        if (release(person))
        {
            log << person -> name << " released." << std::endl;
        }
        else{
            log << person -> name << " ignored." << std::endl;
        }
        refreshTriage();
    }
    else if (tokens[0] == "ISOLATE_TOP")
    {
        int k = std::stoi(tokens[1]);
        std::vector<Person *> topKPerson = isolateTop(k);
        log << "Isolated:";
        for (int i = 0; i < topKPerson.size(); i++)
        {
            log << " " << topKPerson[i] -> name;
        }
        log << std::endl;
        refreshTriage();

    }
    else if (tokens[0] == "QUARANTINE")
    {
        GroupNode* group = findGroup(tokens[2]);
        if (group == nullptr)
        {
            log << "Unknown group " << tokens[2] << "." << std::endl;
        }
        else{
            quarantineGroup(group, true);
            log << "Quarantined group " << group -> groupId << "." << std::endl;
        }
        refreshTriage();       
    }
    else if (tokens[0] == "LIFT")
    {
        GroupNode* group = findGroup(tokens[1]);
        if (group == nullptr)
        {
            log << "Unknown group " << tokens[1] << "." << std::endl;
        }
        else if (!(group -> quarantined))
        {
            log << group -> groupId << " is not quarantined." << std::endl;
        }
        
        else{
            liftQuarantine(group);
            log << "Lifted " << group -> groupId << "." << std::endl;
        }
        refreshTriage();
    }
    else if (tokens[0] == "MOVE")
    {
        Person* person = getPerson(std::stoi(tokens[2]));
        GroupNode* group = findGroup(tokens[3]);
        MoveResult result = movePerson(person, group);
        if (result.outcome == MoveResult::MOVED)
        {
            log << person -> name << " moved to " << group -> groupId << "." << std::endl;
        }
        else if (result.outcome == MoveResult::CANNOT_LEAVE)
        {
            log << person -> name << " cannot leave " << result.blockingGroup -> groupId << " (quarantined)." << std::endl;
        }
        else if (result.outcome == MoveResult::CANNOT_ENTER)
        {
            log << person -> name << " cannot move into " << result.blockingGroup -> groupId << " (quarantined)." << std::endl;
        }
        refreshTriage();
    }
    else if (tokens[0] == "ADVANCE")
    {
        int n = std::stoi(tokens[1]);
        for (int i = 0; i < n; i++)
        {
            advanceDay(log);
        }
        
    }
    else if (tokens[0] == "RISK")
    {
        Person* person = getPerson(std::stoi(tokens[2]));
        if (person -> isEligible())
        {
            int eR = exposure(person -> id, 0);
            int eW = exposure(person -> id, 1);
            int eS = exposure(person -> id, 2);
            log << "Risk of " << person -> name << ": " << (eR + eW + eS) << " [R:" << eR << " W:" << eW << " S:" << eS << "]" << std::endl;
        }
        else{
            if (person -> isolated)
            {
                log << "Risk of " << person -> name << ": none (" << statusToString(person -> status) << (", isolated") << ")" << std::endl;
            }
            else {
                log << "Risk of " << person -> name << ": none (" << statusToString(person -> status) << ")" << std::endl;
            }
        }
    }
    else if (tokens[0] == "TOP")
    {
        int k = std::stoi(tokens[1]);
        std::vector<const TriageNode *> nodes = triage.top(k);
        log << "Top " << k << ":";
        for (int i = 0; i < nodes.size(); i++)
        {
            log << " " << nodes[i] -> name << ":" << nodes[i] -> risk;
        }
        log << std::endl;

    }
    else if (tokens[0] == "RANK")
    {
        Person *person = getPerson(std::stoi(tokens[2]));
        int r = person -> inTriage ? triage.rank(person -> triageKey, person -> id) : -1;
        if (r != -1)
        {
            log << "Rank of " << person -> name << ": " << r << std::endl;
        }
        else
        {
            log << "Rank of " << person -> name << ": none" << std::endl;
        }
    }
    else if (tokens[0] == "KTH")
    {
        int k = std::stoi(tokens[1]);
        const TriageNode *node = triage.kth(k);
        if (node != nullptr)
            {log << "Kth " << k << ": " << node -> name << ":" << node -> risk << std::endl;}
        else
            {log << "Kth " << k << ": none" << std::endl;}
    }
    else if (tokens[0] == "IMPACT")
    {
        GroupNode *group = findGroup(tokens[1]);
        if (group == nullptr)
        {
            log << "Unknown group " << tokens[1] << "." << std::endl;
        }
        else if (group -> quarantined)
        {
            log << group -> groupId << " is already quarantined." << std::endl;
        }
        else
        {
            int r = impact(group);
            log << "Quarantining " << group -> groupId << " would reduce total risk by " << r << "." << std::endl;
        }
    }
        
}


ContactTree &Outbreak::getTree(int index)
{
    if (index == 0)
        return residence;
    if (index == 1)
        return work;
    return school;
}
ContactTree &Outbreak::getTree(char letter) { return getTree(treeIndex(letter)); }
TriageAVL &Outbreak::getTriage() { return triage; }
Person *Outbreak::getPerson(int id) { return (id >= 0 && id < (int)people.size()) ? people[id] : nullptr; }
int Outbreak::getNumPeople() const { return (int)people.size(); }
int Outbreak::getDay() const { return day; }
Parameters &Outbreak::getParameters() { return params; }

Person *Outbreak::addPerson(const std::string &name)
{
    Person *person = new Person((int)people.size(), name);
    people.push_back(person);
    return person;
}

GroupNode *Outbreak::findGroup(const std::string &groupId)
{
    if (groupId.empty() || treeIndex(groupId[0]) < 0)
        return nullptr;
    return getTree(groupId[0]).findGroup(groupId);
}


void Outbreak::loadConfig(const std::string &filename)
{
    std::ifstream in(filename);
    if (!in)
    {
        std::cout << "[Config] " << "Cannot open " << filename << std::endl;
        return;
    }
    std::string line;
    while (std::getline(in, line))
    {
        std::vector<std::string> tokens = parseInputLine(stripComment(line));
        if (tokens.empty())
            continue;
        if (tokens.size() == 4 && tokens[0].size() == 1 && treeIndex(tokens[0][0]) >= 0)
        {
            LevelInfo level;
            level.name = tokens[2];
            level.weight = std::stoi(tokens[3]);
            getTree(tokens[0][0]).addLevel(level);
        }
        else if (tokens[0] == "INFECT_THRESHOLD")
            params.infectThreshold = std::stoi(tokens[1]);
        else if (tokens[0] == "RECOVERY_DAYS")
            params.recoveryDays = std::stoi(tokens[1]);
        else if (tokens[0] == "LIFT_DAYS")
            params.liftDays = std::stoi(tokens[1]);
    }
}

void Outbreak::loadNetwork(const std::string &filename)
{
    std::ifstream in(filename);
    if (!in)
    {
        std::cout << "[Network] " << "Cannot open " << filename << std::endl;
        return;
    }
    std::string line;
    while (std::getline(in, line))
    {
        std::vector<std::string> tokens = parseInputLine(stripComment(line));
        if (tokens.empty() || treeIndex(tokens[0][0]) < 0)
            continue;
        getTree(tokens[0][0]).insertGroupPath(tokens[0]);
    }
}

void Outbreak::loadPeople(const std::string &filename)
{
    std::ifstream in(filename);
    if (!in)
    {
        std::cout << "[People] " << "Cannot open " << filename << std::endl;
        return;
    }
    std::string line;
    while (std::getline(in, line))
    {
        std::vector<std::string> tokens = parseInputLine(stripComment(line));
        if (tokens.size() < 5)
            continue;
        Person *person = addPerson(tokens[1]);
        for (int i = 0; i < NUM_TREES; i++)
        {
            if (tokens[2 + i] == "-")
                continue;
            GroupNode *group = findGroup(tokens[2 + i]);
            if (group == nullptr)
                std::cout << "[People] " << "Unknown group " << tokens[2 + i] << std::endl;
            else
                getTree(i).attachPerson(person, group);
        }
    }
}

void Outbreak::runCommandsFile(const std::string &filename, const std::string &logFile)
{
    std::ifstream in(filename);
    std::ofstream log(logFile);
    if (!in)
    {
        std::cout << "[Commands] " << "Cannot open " << filename << std::endl;
        return;
    }
    std::string line;
    while (std::getline(in, line))
        runCommand(line, log);
}


void Outbreak::writeOutputs(const std::string &networkFile, const std::string &triageFile) const
{
    std::ofstream networkOut(networkFile);
    residence.write(networkOut);
    work.write(networkOut);
    school.write(networkOut);

    std::ofstream triageOut(triageFile);
    std::vector<std::string> lines = triage.levelOrderLines();
    for (size_t i = 0; i < lines.size(); i++)
        triageOut << lines[i] << '\n';
}
