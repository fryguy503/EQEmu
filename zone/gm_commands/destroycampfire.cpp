#include "../client.h"
#include "../fellowship.h"

void command_destroycampfire(Client* c, const Seperator* /*sep*/)
{
	if (!RuleB(Fellowship, Enable) || !RuleB(Fellowship, AllowCampfireBuffCommand)) {
		c->Message(Chat::Fellowship, "The fellowship camp command is not enabled on this server.");
		return;
	}

	FellowshipManager::DestroyCamp(c);
}
