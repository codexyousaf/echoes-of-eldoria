// src/story/story-data.h - the scene text, choice labels, enemies and effects.
// Owner: B. Text is copied from Part 12 of the project guide; effects, enemies
// and choice order follow the table in section 4.5 (the glue applies them).
// fillScene() fills everything of a scene EXCEPT the child links
// (choices[i].next): the StoryTree decides who the children are.
// Includes only shared/*.h (independence rule 2). No raylib here.
#pragma once
#include "shared/types.h"
#include "shared/balance.h"

namespace storydata {

// Scene ids (the SAME id for every copy of a scene).
enum SceneId {
    SC_VILLAGE = 1, SC_FORGE = 2, SC_FOREST = 3, SC_HERMIT = 4,
    SC_STREAM = 5, SC_GATE = 6, SC_POSTERN = 7, SC_DUEL = 8,
    SC_END_STEALTH = 9, SC_END_FORCE = 10, SC_END_MERCY = 11
};

// Add one choice (max 3). Time O(1).
inline void addChoice(SceneNode* n, const char* label, bool needsMoonKey = false) {
    if (n->choiceCount >= 3) return;
    n->choices[n->choiceCount].label = label;
    n->choices[n->choiceCount].next = nullptr;
    n->choices[n->choiceCount].needsMoonKey = needsMoonKey;
    ++n->choiceCount;
}

// Add one one-time effect (max 3). Time O(1).
inline void addEffect(SceneNode* n, EffectType type, const char* name, int value) {
    if (n->effectCount >= 3) return;
    n->effects[n->effectCount].type = type;
    n->effects[n->effectCount].name = name;
    n->effects[n->effectCount].value = value;
    ++n->effectCount;
}

// Fill a freshly created node with the data of scene `id`. Time O(1).
inline void fillScene(SceneNode* n, int id) {
    n->id = id;
    switch (id) {
    case SC_VILLAGE:
        n->title = "Village of Eldoria";
        n->text = "Dawn has not risen over Eldoria for three days. Someone stole the Dawn Crystal from the temple, and the valley sleeps under a grey sky. Elder Mira presses a worn map into your hand: 'Only the fortress of the Shadow Warden could hide it. Choose your road, traveler.'";
        addEffect(n, EFF_START_QUEST, "", QUEST_MAIN);
        addEffect(n, EFF_START_QUEST, "", QUEST_WEAPON);
        addChoice(n, "Visit the blacksmith");
        addChoice(n, "Enter the Whispering Forest");
        break;
    case SC_FORGE:
        n->title = "Brannoch's Forge";
        n->text = "Old Brannoch wipes soot from his brow and looks you over. 'You will not get far with bare hands.' He gives you an Iron Sword and a Healing Potion. 'Bring the light back.'";
        addEffect(n, EFF_GIVE_ITEM, "Iron Sword", 0);
        addEffect(n, EFF_GIVE_ITEM, "Healing Potion", 0);
        addEffect(n, EFF_COMPLETE_QUEST, "", QUEST_WEAPON);
        addChoice(n, "Enter the Whispering Forest");
        break;
    case SC_FOREST:
        n->title = "The Whispering Forest";
        n->text = "Pale trees lean together as if sharing secrets. A starving wolf steps onto the path, ribs showing, teeth bared. There is no way around it.";
        n->enemyId = ENEMY_WOLF;
        addEffect(n, EFF_START_QUEST, "", QUEST_FORTRESS);
        addChoice(n, "Follow the thread of smoke");
        addChoice(n, "Rest by the stream");
        break;
    case SC_HERMIT:
        n->title = "The Hermit's Hut";
        n->text = "In a mossy hut an old hermit pours you tea and offers a silver Moon Key. 'It opens the Warden's hidden postern. Few know of it.' He adds a Healing Potion for the road.";
        addEffect(n, EFF_GIVE_ITEM, "Moon Key", 0);
        addEffect(n, EFF_GIVE_ITEM, "Healing Potion", 0);
        addChoice(n, "Follow the old road to the fortress");
        break;
    case SC_STREAM:
        n->title = "Quiet Stream";
        n->text = "You drink from the cold stream and bind your wounds. The forest is quiet at last.";
        addEffect(n, EFF_HEAL, "", balance::STREAM_HEAL);
        addChoice(n, "Follow the old road to the fortress");
        break;
    case SC_GATE:
        n->title = "Fortress of the Shadow Warden";
        n->text = "The fortress rises from the cliffs like a broken crown. The main gate is chained shut, and shadows pace the battlements. On the road before it, an ice troll rimed with frost bars your way and does not look willing to share. Somewhere inside, the Dawn Crystal is waiting.";
        n->enemyId = ENEMY_TROLL;
        addEffect(n, EFF_COMPLETE_QUEST, "", QUEST_FORTRESS);
        addChoice(n, "Use the Moon Key on the hidden postern", true);   // locked without the key
        addChoice(n, "Storm the main gate");
        break;
    case SC_POSTERN:
        n->title = "The Hidden Postern";
        n->text = "The Moon Key turns without a sound. You slip into the crystal chamber, where the Dawn Crystal glows faintly on its pedestal. The Shadow Warden stands with his back to you.";
        addEffect(n, EFF_DISCOVER, "Dawn Crystal", 0);
        addChoice(n, "Steal the crystal quietly");
        addChoice(n, "Confront the Warden");
        break;
    case SC_DUEL:
        n->title = "Duel with the Shadow Warden";
        n->text = "The Warden turns, eyes like embers. 'You should have stayed in your village.' The air turns cold and your breath fogs as he draws a blade of living shadow.";
        n->enemyId = ENEMY_WARDEN;
        addEffect(n, EFF_DISCOVER, "Dawn Crystal", 0);
        addChoice(n, "Seize the Dawn Crystal");
        addChoice(n, "Lower your weapon and ask him why");
        break;
    case SC_END_STEALTH:
        n->title = "Ending: The Silent Hero";
        n->text = "You lift the crystal and the sky behind the windows turns gold. By the time the Warden notices, you are gone. Dawn returns to Eldoria, and nobody learns how close it came to war.\n\nTHE END";
        n->isEnding = true;
        break;
    case SC_END_FORCE:
        n->title = "Ending: Dawn Restored";
        n->text = "You raise the Dawn Crystal and light floods the hall, scattering the shadows. Eldoria cheers as the sun climbs over the valley. The Warden is gone, and so is the threat.\n\nTHE END";
        n->isEnding = true;
        break;
    case SC_END_MERCY:
        n->title = "Ending: The Truth Behind the Shadow";
        n->text = "The Warden kneels and his armour crumbles to dust. 'A curse bound me here. Only the crystal's light could break it.' He hands you the Dawn Crystal himself, and together you carry the dawn home.\n\nTHE END";
        n->isEnding = true;
        break;
    default:
        break;   // unknown id: node keeps its empty defaults
    }
}

} // namespace storydata
