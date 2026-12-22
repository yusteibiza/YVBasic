namespace YVBasic.Parser.Ast
{
    // Base node
    public abstract class Node { }

    // Statements
    public abstract class StatementNode : Node { }

    public class DimDeclaration : StatementNode
    {
        public string Name { get; set; }
        public string Type { get; set; }
    }

    public class AssignmentNode : StatementNode
    {
        public string Variable { get; set; }
        public ExpressionNode Value { get; set; }
    }

    public class SubNode : StatementNode
    {
        public string Name { get; set; }
        public List<StatementNode> Statements { get; set; } = new List<StatementNode>();
    }

    // Expressions
    public abstract class ExpressionNode : Node { }

    public class LiteralExpression : ExpressionNode
    {
        public string Value { get; set; }
    }

    public class IdentifierExpression : ExpressionNode
    {
        public string Name { get; set; }
    }

    public class BinaryExpression : ExpressionNode
    {
        public ExpressionNode Left { get; set; }
        public string Operator { get; set; }
        public ExpressionNode Right { get; set; }
    }
}
