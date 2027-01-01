enum Relation {
    OWNED, // My own units
    ALLIED, // At war with a common foe, or formal alliance
    ALIGNED, // Similar religion, values, people
    POSITIVE, // You've done them good
    NEUTRAL, // You are unknown
    INDIFFERENT, // You have only slightly annoyed them
    HOSTILE, // Incompatible values, people, religion, or have done them wrong
    WAR, // At war
    VENGEFUL, // At war, but special effort will be focused on you. Atrocities will be commited
};




void loadNationStats();


void loadPersonStats();