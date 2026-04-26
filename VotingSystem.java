import java.util.Scanner;

public class VotingSystem {
    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        System.out.println("Welcome to the Online Voting System!");
        System.out.print("Enter the name of the election: ");
        String electionName = scanner.nextLine();
        
        Election election = new Election(electionName);
        
        boolean running = true;
        while (running) {
            System.out.println("\n--- Main Menu ---");
            System.out.println("1. Register Voter");
            System.out.println("2. Register Candidate");
            System.out.println("3. Cast Vote");
            System.out.println("4. Display Results");
            System.out.println("5. Display Winner");
            System.out.println("6. Exit");
            System.out.print("Choose an option: ");
            
            String choice = scanner.nextLine();
            
            switch (choice) {
                case "1":
                    System.out.print("Enter Voter ID: ");
                    String vId = scanner.nextLine();
                    System.out.print("Enter Voter Name: ");
                    String vName = scanner.nextLine();
                    election.registerVoter(vId, vName);
                    break;
                case "2":
                    System.out.print("Enter Candidate ID: ");
                    String cId = scanner.nextLine();
                    System.out.print("Enter Candidate Name: ");
                    String cName = scanner.nextLine();
                    election.registerCandidate(cId, cName);
                    break;
                case "3":
                    System.out.print("Enter your Voter ID: ");
                    String castVId = scanner.nextLine();
                    System.out.print("Enter Candidate ID you wish to vote for: ");
                    String castCId = scanner.nextLine();
                    election.castVote(castVId, castCId);
                    break;
                case "4":
                    election.displayResults();
                    break;
                case "5":
                    election.displayWinner();
                    break;
                case "6":
                    running = false;
                    System.out.println("Exiting Voting System. Goodbye!");
                    break;
                default:
                    System.out.println("Invalid option. Please try again.");
            }
        }
        
        scanner.close();
    }
}
