=== Structure ===
main {

    image: an image for the background
    feeling, etc: TODO 

    node {
        text: text to display to screen

        options: {
            -> for player 'multiple choice' response
            val: variable name to set in 'backend' based off answer number
            answers: text appearing for each option
        }

        switch: for integer variable n, the following text array will pick the nth option

        input: {
            -> text or other specialized input
            text: placeholder (if needed)
            val: variable name to change in 'backend'
        }
    }

}

Inline Macro List:
    [b][\b] - bolding
    [i][\i] - italics

Example: "Hello [i]Dr. Finklestein[\i], what are you doing here."