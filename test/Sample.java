/**
 * A Java greeting utility.
 * Generates personalised greeting messages.
 */
public class Greeter {

    /**
     * Returns a greeting string for the given name.
     * @param name The person to greet.
     * @return A greeting message.
     */
    public String greet(String name) {
        return "Hello, " + name + "!";
    }

    /** The default greeting prefix. */
    private String prefix;
}
