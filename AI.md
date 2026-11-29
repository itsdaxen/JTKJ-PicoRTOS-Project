# Use of AI

In this work we used AI as an interactive documentation
and explanation tool. Our aim was to understand the C and FreeRTOS concepts.
We also used it to review code we had already written, check our reasoning,
and build confidence in our decisions.

Additionally, we occasionally used AI for mechanical refactoring or cleaning up, where we fully understood our task and instead of slower way of moving code between files, we used AI to do that faster.

The following are some sample questions from those learning discussions. Answers are summaries of the explanations.

## Question: "what is the type of tick in rtos and how can we get ms?"

**Answer summary:** `xTaskGetTickCount()` returns the shared kernel tick count as
`TickType_t`. `pdMS_TO_TICKS` converts milliseconds
to ticks using the configured tick rate.

## Question: "is first_run a good flag I added to the code?"

**Answer summary:** Yes, the first successful reading establishes the previous
acceleration value. Comparing it against an initial zero value could
otherwise falsely count the first ordinary reading as a tap.

## Question: "would continue here successfully skip the whole loop?"

**Answer summary:** `continue` skips the remaining statements of the current
iteration. During the menu-release wait, the code updates button history
and delays before continuing, so that release cannot also edit the draft.
