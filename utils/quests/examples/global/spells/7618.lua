-- Optional Fellowship Calling spell quest. Install as quests/global/spells/7618.lua.
local NO_FELLOWSHIP_CAMPSITE_STRING_ID = 11017

function event_spell_effect(e)
	if not e.target.valid or e.target:GetID() ~= e.caster_id then
		return 0
	end

	local client = e.target:CastToClient()
	if not client.valid then
		return 0
	end

	local camp = client:GetFellowshipCamp()
	if not camp.has_camp or camp.zone_id <= 0 then
		client:MessageString(MT.Red, NO_FELLOWSHIP_CAMPSITE_STRING_ID, 0)
		return 1
	end

	-- Camp coordinates, instance ID, heading, and expiration are available here.
	-- Return 0 to let Fellowship Calling check destination access and move the player.
	return 0
end
