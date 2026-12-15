#include <cli/command/CommandGroup.h>
#include <sstream>

// Too many arguments in my constructor?
// I mean, yeah.
fcli::CommandGroup::CommandGroup (std::string name, bool isRoot)
    : fcli::CommandBase(name), isRoot(isRoot) {}


fcli::CommandGroup* fcli::CommandGroup::setDescription(std::string description)
{
    this->description = description;
    return this;
}

void fcli::CommandGroup::addCommand(CommandBase *command)
{
    // check that a command with this name doesn't already exist.
    for(std::unique_ptr<fcli::CommandBase>& com : subCommands)
    {
        if(command->getName()!=com->getName()) continue;

        std::ostringstream error;
        error<<"Can't add another sub-command with the name "<<com->getName()<<" to Command "<<getName()<<".";
        throw std::invalid_argument(error.str());
    }

    subCommands.push_back(std::unique_ptr<CommandBase>(command));
}

bool fcli::CommandGroup::run(std::vector<std::string>args, std::ostream& out)
{

    // First, try to find a subcommand that fits the bill.
    if (args.size() != 0)
    {
        fcli::CommandBase* subCommand = findSubCommand(args[0]);
        if (subCommand != nullptr)
        {
            // run the subcommand.
            return subCommand->run(std::vector<std::string>(args.begin() + 1, args.end()), out);
        }
    }

    // print a help message.
    if(args.size()>0) out <<"Unrecognized command '"<<args[0]<<"'.\n";
    printHelp(out);

    return false;
}

fcli::CommandBase* fcli::CommandGroup::findSubCommand(std::string name)
{

    for(std::unique_ptr<CommandBase>& command : subCommands)
    {
        if (command->getName() == name)
        {
            return command.get();
        }
    }

    return nullptr;
}

bool fcli::CommandGroup::commandExists(fcli::CommandBase* toFind)
{
    // yes, we exist!
    if(toFind == this) return true;

    // Failing that, do a depth first search I guess?
    for(std::unique_ptr<CommandBase>&  command: subCommands)
    {
        if ( command.get() == toFind) return true;

        // if the command we're looking at is a group, search it as well.
        fcli::CommandGroup* group = dynamic_cast<fcli::CommandGroup*>(command.get());
        if (group != nullptr && group->commandExists(toFind)) return true;

    }

    return false;
}

void fcli::CommandGroup::printHelp(std::ostream& out)
{
    out << "Help for " << name << ": " << description << "\nCommands:\n";
    for (std::unique_ptr<CommandBase>& command : subCommands)
    {
        if (isRoot)
        {
            out << "\t" << command->getName() << " - " << command->getBriefDescription() << "\n";
            continue;
        }
        out << "\t" << name << " " << command->getName() << " - " << command->getBriefDescription() << "\n";
    }
}