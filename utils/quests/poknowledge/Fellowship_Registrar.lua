local FELLOWSHIP_REGISTRATION_INSIGNIA = 34023

function event_say(e)
	if e.message:findi("hail") then
		e.self:Say("You can start a fellowship in the Fellowship window. Ask me for an " .. eq.say_link("insignia") .. " to travel to your fellowship's campsite.")
	elseif e.message:findi("insignia") then
		e.other:SummonItem(FELLOWSHIP_REGISTRATION_INSIGNIA)
	end
end
