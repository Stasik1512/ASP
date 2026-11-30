using Microsoft.AspNetCore.Components;
using Microsoft.EntityFrameworkCore;
using System.ComponentModel;
using System.ComponentModel.DataAnnotations;
using System.ComponentModel.DataAnnotations.Schema;


namespace Academy.Models
{
	[PrimaryKey(nameof(direction), nameof(discipline))]
	public class DisciplinesDirectionsRelation
	{
		[Column("direction", TypeName = "TINYINT")]
		[ForeignKey(nameof(Direction))]
		public int direction { get; set; }


		[Column("discipline", TypeName = "SMALLINT")]
		[ForeignKey(nameof(Discipline))]
		public int discipline { get; set; }

		//Navigation Properties
		public Direction Direction { get; set; }
		public Discipline Discipline { get; set; }
	}
}
