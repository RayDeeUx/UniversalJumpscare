# UniversalFoxyJumpscare Changelog
## v1.2.1
- 2.2091 as a game update was a net negative.
## v1.2.0
- Minor refactors.
## v1.2.0-beta.2
- As expected, a crash happened. Silly me for not checking in on it sooner.
## v1.2.0-beta.1
- Trigger jumpscares on click (inspired by, but not directly copied from, NicknameGG's RobTop Jumpscares mod) and on death (inspired by, but not directly copied from, Weebify's Jumpscare mod).
  - Individual probabilities exist for both types of jumpscares. Fiddle around and see what works for you!
- Recategorized some settings to adjust to the newly introduced jumpscare trigger types.
- <co>This version may have bugs!</c>
## v1.1.3
- Rename the mod to UniversalFoxyJumpscare in a (hopefully) meaningful attempt to hint to others that a jumpscare mod with transparent animated sprite support already exists on the index.
- Update the mod resources to include Foxy from FNAF2.
- Update the mod logo as appropriate.
## v1.1.1 and v1.1.2
- Port to GD 2.2081.
## v1.1.0
- Added Jumpscare Randomization.
  - Register jumpscares in one of three ways:
    - An image file with no corresponding audio file (ex:  `jumpscare.png`  )
    - An image file with an audio file sharing the same name (ex:  `jumpscareOne.gif`  +  `jumpscareOne.mp3`  )
    - A subfolder containing the files  `jumpscare.png`  for the jumpscare image, and  `jumpscareAudio.mp3`  for the jumpscare audio (this third option is specifically for people who also use Weebify's Jumpscare mod, which only happens when playing levels)
  - Jumpscares are selected randomly after the current jumpscare's image portion finishes playing and fades out.
  - You have two folders of jumpscares to choose from. You can choose to get jumpscares from one folder or no folders.
  - Try to keep your jumpscare files small, because jumpscare images can be loaded any time!
  - To reload your custom jumpscare files, find the "Click Me to Reload Jumpscares" button in the mod settings. 
- Added a new option to change how often jumpscare probabilities are calculated.
  - In case the already low probabilities from the probability denominator setting aren't low enough.
  - Options range from 0.01667 (equivalent to 1/60) to 1000 seconds.
## v1.0.1
- Meaningless mod metadata modification. Move along.
## v1.0.0
- Initial release (on GitHub).
