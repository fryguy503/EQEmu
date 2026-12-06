#include "../client.h"
#include "../fellowship.h"

void command_campfirebuff(Client* c, const Seperator* sep)
{
	if (!sep->argnum || !strcasecmp(sep->arg[1], "help")) {
		c->Message(Chat::Fellowship, "Usage: #campfirebuff <camp name or ID>");
		c->Message(Chat::Fellowship, "Camp IDs are shown in the Fellowship camp listings when this feature is enabled.");
		return;
	}

	FellowshipManager::CreateCampByNameOrID(c, sep->argplus[1]);
}
