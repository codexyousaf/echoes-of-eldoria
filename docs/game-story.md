# Echoes of Eldoria: Game Story

## Premise

Dawn has not risen over the village of Eldoria for three days. Someone stole the Dawn Crystal from the temple, and the valley sleeps under a grey sky.
The player travels through 8 scenes, fights 3 enemies and reaches one of 3 endings. Every choice is an edge in a tree, so the whole story is one N-ary tree.

## Scenes at a glance

| Id | Scene | What happens | Choices |
|---|---|---|---|
| 1 | Village of Eldoria | Starts the quests: Recover the Dawn Crystal, Find a weapon | Forge (2), Forest (3) |
| 2 | Brannoch's Forge | Iron Sword (+4 damage) and a Healing Potion. Completes Find a weapon | Forest (3) |
| 3 | Whispering Forest | Fight the Starving Wolf. Starts Find a way into the fortress | Hermit's Hut (4), Quiet Stream (5) |
| 4 | Hermit's Hut | Moon Key and a Healing Potion | Fortress Gate (6) |
| 5 | Quiet Stream | Heal 15 HP | Fortress Gate (6) |
| 6 | Fortress Gate | Fight the Ice Troll. Completes Find a way into the fortress | Hidden Postern (7, needs the Moon Key), Duel (8) |
| 7 | Hidden Postern | A quiet entry to the crystal chamber | Ending 1, Duel (8) |
| 8 | Duel with the Shadow Warden | Fight the Shadow Warden | Ending 2, Ending 3 |
| 9 | Ending: The Silent Hero | Stealth victory | none |
| 10 | Ending: Dawn Restored | Victory by force | none |
| 11 | Ending: The Truth Behind the Shadow | The Warden was cursed, a peaceful ending | none |

## The three battles

| Enemy | Scene | HP | Damage | Gold |
|---|---|---|---|---|
| Starving Wolf | Whispering Forest | 20 | 2 to 5 | 5 |
| Ice Troll | Fortress Gate | 35 | 4 to 8 | 10 |
| Shadow Warden | Duel | 45 | 5 to 9 | 0 |

A battle belongs to a scene and is marked as cleared after the player wins, so it never repeats when the player goes Back.

## The routes

- Stealth: Village, (Forge), Forest, Hermit, Gate, Postern, Steal quietly, Ending 1.
- Force: ... Gate, Storm the main gate, Duel, Seize the crystal, Ending 2.
- Mercy: ... Duel, Spare him, Ending 3.
- No key: Forest, Stream, Gate, Storm, Duel. The stealth route is closed because the player skipped the Hermit.

The Forge is optional. Skipping it means no Iron Sword, which makes the fights harder.

## Story tree statistics

The story tree has 44 nodes, height 8 and 20 leaves.
Some scenes can be reached from several parents. A function builds a fresh copy of the scene for each parent, so every node has exactly one parent. That makes it a true tree and not a graph.
All copies of a scene share the same scene id, so rewards and fights are tracked per scene id, not per node.

| Level | Count |
|---|---|
| Village | 1 |
| Forge | 1 |
| Forest (two copies) | 2 |
| Hermit's Hut | 2 |
| Quiet Stream | 2 |
| Fortress Gate | 4 |
| Hidden Postern | 4 |
| Duel | 8 |
| Endings | 20 |
| Total | 44 |

## Complete scene text

### Scene 1: Village of Eldoria

Dawn has not risen over Eldoria for three days. Someone stole the Dawn Crystal from the temple, and the valley sleeps under a grey sky. Elder Mira presses a worn map into your hand: 'Only the fortress of the Shadow Warden could hide it. Choose your road, traveler.'

- Visit the blacksmith (Scene 2)
- Enter the Whispering Forest (Scene 3)

### Scene 2: Brannoch's Forge

Old Brannoch wipes soot from his brow and looks you over. 'You will not get far with bare hands.' He gives you an Iron Sword and a Healing Potion. 'Bring the light back.'

- Enter the Whispering Forest (Scene 3)

### Scene 3: The Whispering Forest

Pale trees lean together as if sharing secrets. A starving wolf steps onto the path, ribs showing, teeth bared. There is no way around it. (Battle: Starving Wolf)

- Follow the thread of smoke (Scene 4)
- Rest by the stream (Scene 5)

### Scene 4: The Hermit's Hut

In a mossy hut an old hermit pours you tea and offers a silver Moon Key. 'It opens the Warden's hidden postern. Few know of it.' He adds a Healing Potion for the road.

- Follow the old road to the fortress (Scene 6)

### Scene 5: Quiet Stream

You drink from the cold stream and bind your wounds. The forest is quiet at last.

- Follow the old road to the fortress (Scene 6)

### Scene 6: Fortress of the Shadow Warden

The fortress rises from the cliffs like a broken crown. The main gate is chained shut, and shadows pace the battlements. On the road before it, an ice troll rimed with frost bars your way and does not look willing to share. Somewhere inside, the Dawn Crystal is waiting. (Battle: Ice Troll)

- Use the Moon Key on the hidden postern, needs Moon Key (Scene 7)
- Storm the main gate (Scene 8)

### Scene 7: The Hidden Postern

The Moon Key turns without a sound. You slip into the crystal chamber, where the Dawn Crystal glows faintly on its pedestal. The Shadow Warden stands with his back to you.

- Steal the crystal quietly (Ending 1)
- Confront the Warden (Scene 8)

### Scene 8: Duel with the Shadow Warden

The Warden turns, eyes like embers. 'You should have stayed in your village.' The air turns cold and your breath fogs as he draws a blade of living shadow. (Battle: Shadow Warden)

- Seize the Dawn Crystal (Ending 2)
- Lower your weapon and ask him why (Ending 3)

### Ending 1: The Silent Hero

You lift the crystal and the sky behind the windows turns gold. By the time the Warden notices, you are gone. Dawn returns to Eldoria, and nobody learns how close it came to war.

THE END

### Ending 2: Dawn Restored

You raise the Dawn Crystal and light floods the hall, scattering the shadows. Eldoria cheers as the sun climbs over the valley. The Warden is gone, and so is the threat.

THE END

### Ending 3: The Truth Behind the Shadow

The Warden kneels and his armour crumbles to dust. 'A curse bound me here. Only the crystal's light could break it.' He hands you the Dawn Crystal himself, and together you carry the dawn home.

THE END
